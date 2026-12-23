#include "app/app.h"

#include <algorithm>
#include <string>
#include <utility>

#include "app/board_overlay.h"
#include "app/error_message.h"
#include "app/promotion_picker.h"
#include "core/castling.h"
#include "core/move_generation.h"

namespace chess2d {
namespace {

constexpr Size kInitialWindowSize = {1000, 750};
constexpr float kPanelWidth = 320;
// Leaves room for the side panel and a usable board.
constexpr Size kMinimumWindowSize = {800, 600};

// A new part of the user interface needs a second frame to find its size, and a
// third to react to the mouse there. Only then may the game sleep.
constexpr int kFramesBeforeSleep = 3;

Size Scaled(Size size, float scale) {
  return {static_cast<int>(static_cast<float>(size.width) * scale),
          static_cast<int>(static_cast<float>(size.height) * scale)};
}

Move Reversed(const Move& move) {
  return {.from = move.to, .to = move.from, .promotion = std::nullopt};
}

}  // namespace

std::unique_ptr<App> App::Create() {
  std::unique_ptr<Window> window = Window::Open("2D Chess", kInitialWindowSize);
  if (window == nullptr) return nullptr;

  std::string error;
  std::unique_ptr<BoardView> board_view = BoardView::Create(error);
  if (board_view == nullptr) {
    ShowErrorMessage("Could not prepare the drawing.\n\nDetails: " + error);
    return nullptr;
  }

  std::unique_ptr<Gui> gui = Gui::Create(*window);
  if (gui == nullptr) {
    ShowErrorMessage("Could not prepare the side panel.");
    return nullptr;
  }
  window->SetMinimumSize(Scaled(kMinimumWindowSize, gui->scale()));
  return std::unique_ptr<App>(
      new App(std::move(window), std::move(board_view), std::move(gui)));
}

App::App(std::unique_ptr<Window> window, std::unique_ptr<BoardView> board_view,
         std::unique_ptr<Gui> gui)
    : window_(std::move(window)),
      board_view_(std::move(board_view)),
      gui_(std::move(gui)) {}

void App::Run() {
  int quiet_frames = 0;
  while (!window_->ShouldClose()) {
    DrawFrame();
    const bool is_moving = IsMoving();
    frame_rate_.AddFrame(is_moving);
    frame_limiter_.Wait(settings_.fps_limit);

    // Sleeping while input is waiting would leave clicks without an answer.
    const bool is_quiet = !is_moving && !gui_->HasWaitingInput();
    quiet_frames = is_quiet ? quiet_frames + 1 : 0;
    if (quiet_frames < kFramesBeforeSleep) {
      window_->PollEvents();
    } else {
      window_->WaitForEvents();
      quiet_frames = 0;
    }
  }
}

void App::DrawFrame() {
  const Areas areas = CurrentAreas();

  gui_->BeginFrame();
  // The board is still where the player saw it when clicking. Flipping comes
  // after this, and the layout for drawing is made last.
  HandleMouse(BoardLayout(areas.board_pixels, bottom_));
  HandlePromotion(areas.board_center);
  HandlePanel(areas);

  const BoardLayout layout(areas.board_pixels, bottom_);
  const Highlights highlights = CurrentHighlights();
  const std::vector<LiftedPiece> lifted = LiftedPieces(layout);
  std::vector<Square> lifted_squares;
  lifted_squares.reserve(lifted.size());
  for (const LiftedPiece& piece : lifted) {
    lifted_squares.push_back(piece.square);
  }
  board_view_->Draw(game_.position(), highlights, lifted_squares, layout,
                    window_->FramebufferSize());

  const BoardOverlay overlay(layout, window_->WindowSize(),
                             window_->FramebufferSize());
  if (settings_.show_square_names) overlay.DrawEdgeNames(bottom_);
  overlay.DrawMoveNames(highlights);
  overlay.DrawLiftedPieces(game_.position(), lifted);
  gui_->Render();
  window_->SwapBuffers();
}

void App::HandleMouse(const BoardLayout& layout) {
  if (game_.GetOutcome() != Outcome::kOngoing) return;

  const std::optional<Point> pixel = MousePixel();
  const std::optional<Square> square =
      pixel ? layout.SquareAt(*pixel) : std::nullopt;
  if (gui_->WasPressedOutsidePanels()) {
    const std::optional<Move> move = player_.Press(game_.position(), square);
    if (move) Play(*move, Arrival::kSlides);
  } else if (gui_->WasReleased()) {
    const std::optional<Move> move = player_.Release(game_.position(), square);
    if (move) Play(*move, Arrival::kDropped);
  }
}

void App::HandlePromotion(Point board_center) {
  if (!player_.is_choosing_promotion()) return;

  const std::optional<PieceType> piece =
      DrawPromotionPicker(board_center, game_.position().side_to_move());
  if (!piece) return;
  if (const std::optional<Move> move = player_.ChoosePromotion(*piece)) {
    Play(*move, Arrival::kSlides);
  }
}

void App::HandlePanel(const Areas& areas) {
  const FpsLimit previous_limit = settings_.fps_limit;
  const PanelAction action = side_panel_.Draw(game_, frame_rate_, settings_,
                                              areas.panel_corner, areas.panel);
  if (settings_.fps_limit != previous_limit) {
    window_->SetVsync(settings_.fps_limit != FpsLimit::kUnlimited);
  }

  switch (action) {
    case PanelAction::kNone:
      return;
    case PanelAction::kNewGame:
      game_ = Game();
      player_.Reset();
      slide_.Start({});
      return;
    case PanelAction::kUndo:
      Undo();
      return;
    case PanelAction::kFlipBoard:
      bottom_ = Opponent(bottom_);
      return;
  }
}

void App::Play(const Move& move, Arrival arrival) {
  if (!game_.Play(move)) return;
  // The board has changed, so an older slide would move the wrong piece.
  slide_.Start({});
  if (!settings_.slide_pieces) return;

  std::vector<Move> sliding;
  if (arrival == Arrival::kSlides) sliding.push_back(move);
  const PieceType moved = game_.history().back().piece.type;
  if (const std::optional<Move> rook = CastlingRookMove(moved, move)) {
    sliding.push_back(*rook);
  }
  slide_.Start(std::move(sliding));
}

void App::Undo() {
  if (game_.history().empty()) return;

  const PlayedMove undone = game_.history().back();
  game_.Undo();
  player_.Reset();
  slide_.Start({});
  if (!settings_.slide_pieces) return;

  std::vector<Move> sliding = {Reversed(undone.move)};
  if (const std::optional<Move> rook =
          CastlingRookMove(undone.piece.type, undone.move)) {
    sliding.push_back(Reversed(*rook));
  }
  slide_.Start(std::move(sliding));
}

bool App::IsDragging() const {
  return player_.is_holding() && gui_->IsDragging();
}

// Returns where the mouse is in framebuffer pixels, which the board uses.
std::optional<Point> App::MousePixel() const {
  const std::optional<Point> mouse = gui_->MousePosition();
  if (!mouse) return std::nullopt;
  return ToFramebufferPixels(*mouse, window_->WindowSize(),
                             window_->FramebufferSize());
}

// Returns the pieces in the air: one in the player's hand, or sliding ones.
std::vector<LiftedPiece> App::LiftedPieces(const BoardLayout& layout) const {
  std::vector<LiftedPiece> pieces = slide_.Pieces(layout);
  const std::optional<Point> mouse = MousePixel();
  if (IsDragging() && mouse) {
    // Hold the piece by its middle.
    const float half = layout.square_size() / 2;
    pieces.push_back({*player_.selected(), {mouse->x - half, mouse->y - half}});
  }
  return pieces;
}

App::Areas App::CurrentAreas() const {
  const Size window = window_->WindowSize();
  const int panel_width =
      std::min(window.width, static_cast<int>(kPanelWidth * gui_->scale()));
  const int board_width = window.width - panel_width;
  const auto board_right = static_cast<float>(board_width);
  const auto bottom = static_cast<float>(window.height);
  const Point board_pixels = ToFramebufferPixels({board_right, bottom}, window,
                                                 window_->FramebufferSize());
  return {
      .board_pixels = {static_cast<int>(board_pixels.x),
                       static_cast<int>(board_pixels.y)},
      .board_center = {board_right / 2, bottom / 2},
      .panel_corner = {board_right, 0},
      .panel = {panel_width, window.height},
  };
}

Highlights App::CurrentHighlights() const {
  const Position& position = game_.position();
  Highlights highlights;
  highlights.inspected_move = side_panel_.hovered_move();
  if (!game_.history().empty()) {
    highlights.last_move = game_.history().back().move;
  }
  if (IsInCheck(position, position.side_to_move())) {
    highlights.check = position.KingSquare(position.side_to_move());
  }
  if (const std::optional<Square> selected = player_.selected()) {
    highlights.selected = selected;
    for (const Move& move : LegalMovesFrom(position, *selected)) {
      // Promotions are four moves to the same square, one after another.
      const bool is_new =
          highlights.targets.empty() || highlights.targets.back() != move.to;
      if (is_new) highlights.targets.push_back(move.to);
    }
  }
  return highlights;
}

}  // namespace chess2d
