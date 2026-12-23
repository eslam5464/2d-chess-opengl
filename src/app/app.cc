#include "app/app.h"

#include <algorithm>
#include <string>
#include <utility>

#include "app/error_message.h"
#include "app/promotion_picker.h"
#include "core/move_generation.h"

namespace chess2d {
namespace {

constexpr Size kInitialWindowSize = {1000, 750};
constexpr float kPanelWidth = 250;
// Leaves room for the side panel and a usable board.
constexpr Size kMinimumWindowSize = {800, 600};

// A new part of the user interface needs a second frame to find its size, and a
// third to react to the mouse there.
constexpr int kFramesPerEvent = 3;

Size Scaled(Size size, float scale) {
  return {static_cast<int>(static_cast<float>(size.width) * scale),
          static_cast<int>(static_cast<float>(size.height) * scale)};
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
  while (!window_->ShouldClose()) {
    // Sleeping while input is waiting would leave clicks without an answer.
    for (int frame = 0; frame < kFramesPerEvent || gui_->HasWaitingInput();
         ++frame) {
      DrawFrame();
    }
    window_->WaitForEvents();
  }
}

void App::DrawFrame() {
  const Areas areas = CurrentAreas();

  gui_->BeginFrame();
  // The board is still where the player saw it when clicking. Flipping comes
  // after this, and the layout for drawing is made last.
  HandleBoardClick(BoardLayout(areas.board_pixels, bottom_));
  HandlePromotion(areas.board_center);
  HandlePanel(side_panel_.Draw(game_, areas.panel_corner, areas.panel));

  board_view_->Draw(game_.position(), CurrentHighlights(),
                    BoardLayout(areas.board_pixels, bottom_),
                    window_->FramebufferSize());
  gui_->Render();
  window_->SwapBuffers();
}

void App::HandleBoardClick(const BoardLayout& layout) {
  const std::optional<Point> click = gui_->ClickOutsidePanels();
  if (!click || game_.GetOutcome() != Outcome::kOngoing) return;

  const Point pixel = ToFramebufferPixels(*click, window_->WindowSize(),
                                          window_->FramebufferSize());
  const std::optional<Move> move =
      player_.ClickSquare(game_.position(), layout.SquareAt(pixel));
  if (move) game_.Play(*move);
}

void App::HandlePromotion(Point board_center) {
  if (!player_.is_choosing_promotion()) return;

  const std::optional<PieceType> piece = DrawPromotionPicker(board_center);
  if (!piece) return;
  if (const std::optional<Move> move = player_.ChoosePromotion(*piece)) {
    game_.Play(*move);
  }
}

void App::HandlePanel(PanelAction action) {
  switch (action) {
    case PanelAction::kNone:
      return;
    case PanelAction::kNewGame:
      game_ = Game();
      player_.Reset();
      return;
    case PanelAction::kUndo:
      game_.Undo();
      player_.Reset();
      return;
    case PanelAction::kFlipBoard:
      bottom_ = Opponent(bottom_);
      return;
  }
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
  if (!game_.history().empty()) {
    highlights.last_move = game_.history().back().move;
  }
  if (IsInCheck(position, position.side_to_move())) {
    highlights.check = position.KingSquare(position.side_to_move());
  }
  if (const std::optional<Square> selected = player_.selected()) {
    highlights.selected = selected;
    for (const Move& move : LegalMovesFrom(position, *selected)) {
      highlights.targets.push_back(move.to);
    }
  }
  return highlights;
}

}  // namespace chess2d
