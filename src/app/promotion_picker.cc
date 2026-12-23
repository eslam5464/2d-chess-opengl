#include "app/promotion_picker.h"

#include <imgui.h>

#include "app/piece_picture.h"

namespace chess2d {
namespace {

struct Choice {
  const char* label;
  PieceType piece;
};
constexpr Choice kChoices[] = {{"Queen", PieceType::kQueen},
                               {"Rook", PieceType::kRook},
                               {"Bishop", PieceType::kBishop},
                               {"Knight", PieceType::kKnight}};

// Measured in lines of text.
constexpr float kButtonWidth = 4;

// Draws a button with a picture of the piece above its name.
bool PieceButton(const Choice& choice, Color color) {
  const float line = ImGui::GetTextLineHeight();
  const float width = kButtonWidth * line;
  const ImVec2 corner = ImGui::GetCursorScreenPos();
  ImGui::PushStyleVar(ImGuiStyleVar_ButtonTextAlign, {0.5F, 1.0F});
  const bool pressed = ImGui::Button(choice.label, {width, width + line});
  ImGui::PopStyleVar();
  DrawPiece(*ImGui::GetWindowDrawList(), {choice.piece, color},
            {corner.x, corner.y}, width);
  return pressed;
}

}  // namespace

std::optional<PieceType> DrawPromotionPicker(Point center, Color color) {
  ImGui::SetNextWindowPos({center.x, center.y}, ImGuiCond_Always, {0.5F, 0.5F});
  ImGui::Begin("Promotion", nullptr,
               ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                   ImGuiWindowFlags_AlwaysAutoResize);
  ImGui::TextUnformatted("Promote the pawn to:");
  std::optional<PieceType> chosen;
  for (const Choice& choice : kChoices) {
    if (PieceButton(choice, color)) chosen = choice.piece;
    ImGui::SameLine();  // Keep the next button on this row.
  }
  ImGui::End();
  return chosen;
}

}  // namespace chess2d
