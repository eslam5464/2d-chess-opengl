#include "app/side_panel.h"

#include <imgui.h>

#include <algorithm>
#include <string>
#include <vector>

#include "app/new_game_view.h"
#include "app/piece_picture.h"
#include "app/settings_view.h"
#include "core/castling.h"
#include "core/material.h"
#include "core/move_generation.h"
#include "core/names.h"

namespace chess2d {
namespace {

// The status is larger than the other text.
constexpr float kStatusTextScale = 1.3F;
// Enough for the longest message.
constexpr float kStatusLines = 2;

// How far apart captured pieces are, compared to their size.
constexpr float kCaptureSpacing = 0.8F;
// The space inside the box that explains a move, compared to the panel's.
constexpr float kBoxPadding = 0.7F;
// Measured in lines of text.
constexpr float kArrowLength = 0.8F;
constexpr float kWordGap = 0.3F;
// Fractions of the arrow's length and of its head.
constexpr float kArrowHead = 0.5F;
constexpr float kArrowThickness = 0.25F;

constexpr ImGuiTableFlags kMoveTable = ImGuiTableFlags_ScrollY |
                                       ImGuiTableFlags_RowBg |
                                       ImGuiTableFlags_SizingStretchProp;

std::string TurnText(const Game& game, const GameSetup& setup) {
  const Color side = game.position().side_to_move();
  if (setup.computer == side) return "Computer is thinking";
  std::string text = setup.computer ? "Your move" : NameOf(side) + " to move";
  if (IsInCheck(game.position(), side)) text += ", in check";
  return text;
}

std::string WinText(Color winner, const GameSetup& setup) {
  if (!setup.computer) return "Checkmate. " + NameOf(winner) + " wins.";
  return setup.computer == winner ? "Checkmate. The computer wins."
                                  : "Checkmate. You win!";
}

std::string StatusOf(const Game& game, const GameSetup& setup) {
  const Color side = game.position().side_to_move();
  switch (game.GetOutcome()) {
    case Outcome::kOngoing:
      return TurnText(game, setup);
    case Outcome::kCheckmate:
      return WinText(Opponent(side), setup);
    case Outcome::kStalemate:
      return "Draw: " + NameOf(side) + " has no legal move.";
    case Outcome::kFiftyMoveRule:
      return "Draw: 50 moves without a capture or pawn move.";
    case Outcome::kThreefoldRepetition:
      return "Draw: the same position three times.";
    case Outcome::kInsufficientMaterial:
      return "Draw: too few pieces left for checkmate.";
  }
  return "";
}

// Always takes the same height, so that the buttons below never move away from
// the mouse when the text changes.
void DrawStatus(const Game& game, const GameSetup& setup) {
  ImGui::PushFont(nullptr, ImGui::GetStyle().FontSizeBase * kStatusTextScale);
  const float height = kStatusLines * ImGui::GetTextLineHeightWithSpacing();
  ImGui::BeginChild("Status", {0, height});
  ImGui::TextWrapped("%s", StatusOf(game, setup).c_str());
  ImGui::EndChild();
  ImGui::PopFont();
}

// Draws a button that takes half of the panel.
bool HalfButton(const char* label) {
  const ImGuiStyle& style = ImGui::GetStyle();
  const float width = (ImGui::GetWindowWidth() - 2 * style.WindowPadding.x -
                       style.ItemSpacing.x) /
                      2;
  return ImGui::Button(label, {width, 0});
}

// Draws the speed on the last line of the panel.
void DrawFrameRate(const FrameRate& frame_rate) {
  ImGui::SetCursorPosY(ImGui::GetWindowHeight() -
                       ImGui::GetStyle().WindowPadding.y -
                       ImGui::GetTextLineHeight());
  if (frame_rate.is_moving()) {
    ImGui::TextDisabled("FPS %d", frame_rate.fps());
  } else {
    // Nothing is drawn between moves, so the last speed is the useful one.
    ImGui::TextDisabled("FPS 0 (last move %d)", frame_rate.fps());
  }
}

// Returns the pieces that this side has lost, the least valuable first.
std::vector<Piece> LostPieces(const Game& game, Color color) {
  std::vector<Piece> lost;
  for (const PlayedMove& played : game.history()) {
    if (played.captured && played.captured->color == color) {
      lost.push_back(*played.captured);
    }
  }
  std::stable_sort(lost.begin(), lost.end(),
                   [](const Piece& a, const Piece& b) {
                     return PieceValue(a.type) < PieceValue(b.type);
                   });
  return lost;
}

// Draws one row: the pieces this side has captured, and by how many points it
// is ahead. Always takes the same height.
void DrawCaptures(const Game& game, Color color) {
  ImGui::AlignTextToFramePadding();
  ImGui::TextDisabled("%s took", NameOf(color).c_str());
  ImGui::SameLine();

  const std::vector<Piece> pieces = LostPieces(game, Opponent(color));
  const int lead = MaterialLead(game.position(), color);
  const float room = ImGui::GetContentRegionAvail().x -
                     ImGui::CalcTextSize("+00").x -
                     ImGui::GetStyle().ItemSpacing.x;
  const float size = PictureSize();
  // Many pieces overlap, so that they always fit in one row.
  const float step = std::min(
      size * kCaptureSpacing,
      (room - size) / std::max(static_cast<float>(pieces.size()) - 1, 1.0F));
  const float left = ImGui::GetCursorPosX();
  const float top = ImGui::GetCursorPosY();
  ImGui::SetCursorPosY(top + (ImGui::GetFrameHeight() - size) / 2);
  PiecePictures(pieces, step);
  // Come back, so that the row looks the same without any pieces.
  ImGui::SetCursorPos({left, top});
  ImGui::Dummy({room, ImGui::GetFrameHeight()});
  ImGui::SameLine();
  ImGui::AlignTextToFramePadding();
  if (lead > 0) {
    ImGui::Text("+%d", lead);
  } else {
    ImGui::NewLine();
  }
}

// Writes text in the middle of a row that is as high as a picture.
void RowText(const std::string& text) {
  const float top = ImGui::GetCursorPosY();
  ImGui::SetCursorPosY(top + (PictureSize() - ImGui::GetTextLineHeight()) / 2);
  ImGui::TextUnformatted(text.c_str());
}

// Draws an arrow to the right in such a row. The font does not have one.
void RowArrow() {
  const float length = ImGui::GetTextLineHeight() * kArrowLength;
  const float head = length * kArrowHead;
  const ImVec2 corner = ImGui::GetCursorScreenPos();
  ImGui::Dummy({length, PictureSize()});

  const ImU32 color = ImGui::GetColorU32(ImGuiCol_TextDisabled);
  const ImVec2 tip = {corner.x + length, corner.y + PictureSize() / 2};
  ImDrawList& draw_list = *ImGui::GetWindowDrawList();
  draw_list.AddLine({corner.x, tip.y}, {tip.x - head, tip.y}, color,
                    head * kArrowThickness);
  draw_list.AddTriangleFilled({tip.x - head, tip.y - head / 2}, tip,
                              {tip.x - head, tip.y + head / 2}, color);
}

// Explains a move in words, in a box next to the item drawn last. The box stays
// in the panel, so that it never covers the squares marked on the board.
void DrawExplanation(const PlayedMove& played) {
  const float gap = ImGui::GetStyle().ItemSpacing.y;
  // As wide as the whole panel, so that a sentence fits on one line.
  const ImVec2 margin = ImGui::GetStyle().WindowPadding;
  const float left = ImGui::GetWindowPos().x - margin.x;
  const float width = ImGui::GetWindowWidth() + 2 * margin.x;
  const bool fits_below =
      ImGui::GetItemRectMax().y < ImGui::GetMainViewport()->Size.y / 2;
  if (fits_below) {
    ImGui::SetNextWindowPos({left, ImGui::GetItemRectMax().y + gap});
  } else {
    ImGui::SetNextWindowPos({left, ImGui::GetItemRectMin().y - gap},
                            ImGuiCond_Always, {0, 1});
  }
  ImGui::SetNextWindowSize({width, 0});
  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,
                      {margin.x * kBoxPadding, margin.y * kBoxPadding});
  ImGui::BeginTooltip();
  ImGui::TextWrapped("%s", played.description.sentence.c_str());
  for (const std::string& note : played.description.notes) {
    ImGui::TextWrapped("%s", note.c_str());
  }
  ImGui::TextDisabled("Notation: %s", played.notation.c_str());
  ImGui::EndTooltip();
  ImGui::PopStyleVar();
}

// Describes a move without chess notation: a picture of the piece, where it
// came from and where it went.
void DrawMove(const PlayedMove& played) {
  const Move& move = played.move;
  ImGui::BeginGroup();
  const float top = ImGui::GetCursorPosY();
  const float gap = ImGui::GetTextLineHeight() * kWordGap;
  // Every part of the row starts at the same height.
  const auto next_part = [top, gap] {
    ImGui::SameLine(0, gap);
    ImGui::SetCursorPosY(top);
  };

  PiecePicture(played.piece);
  next_part();
  if (CastlingRookMove(played.piece.type, move)) {
    RowText("castles");
  } else {
    RowText(move.from.Name());
    next_part();
    if (played.captured) {
      RowText("x");
    } else {
      RowArrow();
    }
    next_part();
    RowText(move.to.Name());
  }
  if (move.promotion) {
    next_part();
    PiecePicture({*move.promotion, played.piece.color});
  }
  ImGui::EndGroup();
}

}  // namespace

PanelAction SidePanel::Draw(const PanelContent& content, Settings& settings,
                            Point top_left, Size size) {
  ImGui::SetNextWindowPos({top_left.x, top_left.y});
  ImGui::SetNextWindowSize(
      {static_cast<float>(size.width), static_cast<float>(size.height)});
  ImGui::Begin("Side panel", nullptr,
               ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove);

  hovered_move_.reset();
  DrawStatus(content.game, content.setup);
  PanelAction action = PanelAction::kNone;
  switch (view_) {
    case View::kGame:
      action = DrawGameView(content, settings);
      break;
    case View::kNewGame:
      action = DrawNewGame();
      break;
    case View::kSettings:
      if (DrawSettingsView(settings)) view_ = View::kGame;
      break;
  }
  if (settings.show_fps) DrawFrameRate(content.frame_rate);
  ImGui::End();
  return action;
}

PanelAction SidePanel::DrawNewGame() {
  const NewGameChoice choice = DrawNewGameView(next_setup_);
  if (choice == NewGameChoice::kNone) return PanelAction::kNone;
  view_ = View::kGame;
  return choice == NewGameChoice::kStart ? PanelAction::kNewGame
                                         : PanelAction::kNone;
}

PanelAction SidePanel::DrawGameView(const PanelContent& content,
                                    const Settings& settings) {
  const Game& game = content.game;
  PanelAction action = PanelAction::kNone;
  if (HalfButton("New game")) {
    // Offer the same kind of game again.
    next_setup_ = content.setup;
    view_ = View::kNewGame;
  }
  ImGui::SameLine();
  ImGui::BeginDisabled(!content.can_undo);
  if (HalfButton("Undo")) action = PanelAction::kUndo;
  ImGui::EndDisabled();
  if (HalfButton("Flip board")) action = PanelAction::kFlipBoard;
  ImGui::SameLine();
  if (HalfButton("Settings")) view_ = View::kSettings;

  DrawCaptures(game, Color::kWhite);
  DrawCaptures(game, Color::kBlack);
  // Leave room for the frame rate below the list.
  DrawMoves(game,
            settings.show_fps ? ImGui::GetTextLineHeightWithSpacing() : 0);
  return action;
}

void SidePanel::DrawMoves(const Game& game, float room_below) {
  // BeginTable() returns false when there is no room to draw anything.
  if (!ImGui::BeginTable("Moves", 3, kMoveTable, {0, -room_below})) return;
  ImGui::TableSetupColumn("Number", ImGuiTableColumnFlags_WidthStretch, 0.3F);
  ImGui::TableSetupColumn("White", ImGuiTableColumnFlags_WidthStretch, 1.0F);
  ImGui::TableSetupColumn("Black", ImGuiTableColumnFlags_WidthStretch, 1.0F);

  const std::vector<PlayedMove>& moves = game.history();
  for (std::size_t i = 0; i < moves.size(); ++i) {
    // Each row holds a move by White and the answer by Black.
    if (i % 2 == 0) {
      ImGui::TableNextColumn();
      RowText(std::to_string(i / 2 + 1) + ".");
    }
    ImGui::TableNextColumn();
    DrawMove(moves[i]);
    if (ImGui::IsItemHovered()) {
      DrawExplanation(moves[i]);
      hovered_move_ = moves[i].move;
    }
  }
  if (moves.size() > moves_drawn_) ImGui::SetScrollHereY(1.0F);
  moves_drawn_ = moves.size();
  ImGui::EndTable();
}

}  // namespace chess2d
