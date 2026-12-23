#include "app/side_panel.h"

#include <imgui.h>

#include <string>
#include <vector>

#include "core/move_generation.h"

namespace chess2d {
namespace {

// The status is larger than the other text.
constexpr float kStatusTextScale = 1.3F;
// Enough for the longest message.
constexpr float kStatusLines = 3;

constexpr ImGuiWindowFlags kFixedWindow = ImGuiWindowFlags_NoDecoration |
                                          ImGuiWindowFlags_NoMove |
                                          ImGuiWindowFlags_NoSavedSettings;

constexpr ImGuiTableFlags kMoveTable = ImGuiTableFlags_ScrollY |
                                       ImGuiTableFlags_RowBg |
                                       ImGuiTableFlags_SizingStretchProp;

struct PromotionChoice {
  const char* label;
  PieceType piece;
};
constexpr PromotionChoice kPromotionChoices[] = {
    {"Queen", PieceType::kQueen},
    {"Rook", PieceType::kRook},
    {"Bishop", PieceType::kBishop},
    {"Knight", PieceType::kKnight}};

std::string NameOf(Color color) {
  return color == Color::kWhite ? "White" : "Black";
}

std::string StatusOf(const Game& game) {
  const Color side = game.position().side_to_move();
  switch (game.GetOutcome()) {
    case Outcome::kOngoing:
      return NameOf(side) + " to move" +
             (IsInCheck(game.position(), side) ? ", in check" : "");
    case Outcome::kCheckmate:
      return "Checkmate. " + NameOf(Opponent(side)) + " wins.";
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
void DrawStatus(const Game& game) {
  ImGui::PushFont(nullptr, ImGui::GetStyle().FontSizeBase * kStatusTextScale);
  const float height = kStatusLines * ImGui::GetTextLineHeightWithSpacing();
  ImGui::BeginChild("Status", {0, height});
  ImGui::TextWrapped("%s", StatusOf(game).c_str());
  ImGui::EndChild();
  ImGui::PopFont();
}

// Draws a button as wide as the panel.
bool WideButton(const char* label) { return ImGui::Button(label, {-1, 0}); }

PanelAction DrawButtons(bool can_undo) {
  PanelAction action = PanelAction::kNone;
  if (WideButton("New game")) action = PanelAction::kNewGame;
  ImGui::BeginDisabled(!can_undo);
  if (WideButton("Undo")) action = PanelAction::kUndo;
  ImGui::EndDisabled();
  if (WideButton("Flip board")) action = PanelAction::kFlipBoard;
  return action;
}

}  // namespace

PanelAction SidePanel::Draw(const Game& game, Point top_left, Size size) {
  ImGui::SetNextWindowPos({top_left.x, top_left.y});
  ImGui::SetNextWindowSize(
      {static_cast<float>(size.width), static_cast<float>(size.height)});
  ImGui::Begin("Side panel", nullptr, kFixedWindow);

  DrawStatus(game);

  const PanelAction action = DrawButtons(!game.history().empty());
  DrawMoves(game);
  ImGui::End();
  return action;
}

void SidePanel::DrawMoves(const Game& game) {
  // BeginTable() returns false when there is no room to draw anything.
  if (!ImGui::BeginTable("Moves", 3, kMoveTable)) return;
  ImGui::TableSetupColumn("Number", ImGuiTableColumnFlags_WidthStretch, 0.5F);
  ImGui::TableSetupColumn("White", ImGuiTableColumnFlags_WidthStretch, 1.0F);
  ImGui::TableSetupColumn("Black", ImGuiTableColumnFlags_WidthStretch, 1.0F);

  const std::vector<PlayedMove>& moves = game.history();
  for (std::size_t i = 0; i < moves.size(); ++i) {
    // Each row holds a move by White and the answer by Black.
    if (i % 2 == 0) {
      ImGui::TableNextColumn();
      ImGui::TextDisabled("%s.", std::to_string(i / 2 + 1).c_str());
    }
    ImGui::TableNextColumn();
    ImGui::TextUnformatted(moves[i].notation.c_str());
  }
  if (moves.size() > moves_drawn_) ImGui::SetScrollHereY(1.0F);
  moves_drawn_ = moves.size();
  ImGui::EndTable();
}

std::optional<PieceType> DrawPromotionPicker(Point center) {
  ImGui::SetNextWindowPos({center.x, center.y}, ImGuiCond_Always, {0.5F, 0.5F});
  ImGui::Begin("Promotion", nullptr,
               kFixedWindow | ImGuiWindowFlags_AlwaysAutoResize);
  ImGui::TextUnformatted("Promote the pawn to:");
  std::optional<PieceType> chosen;
  for (const PromotionChoice& choice : kPromotionChoices) {
    if (choice.piece != PieceType::kQueen) ImGui::SameLine();
    if (ImGui::Button(choice.label)) chosen = choice.piece;
  }
  ImGui::End();
  return chosen;
}

}  // namespace chess2d
