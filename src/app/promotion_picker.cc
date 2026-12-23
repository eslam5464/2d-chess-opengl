#include "app/promotion_picker.h"

#include <imgui.h>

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

}  // namespace

std::optional<PieceType> DrawPromotionPicker(Point center) {
  ImGui::SetNextWindowPos({center.x, center.y}, ImGuiCond_Always, {0.5F, 0.5F});
  ImGui::Begin("Promotion", nullptr,
               ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                   ImGuiWindowFlags_AlwaysAutoResize);
  ImGui::TextUnformatted("Promote the pawn to:");
  std::optional<PieceType> chosen;
  for (const Choice& choice : kChoices) {
    if (ImGui::Button(choice.label)) chosen = choice.piece;
    ImGui::SameLine();  // Keep the next button on this row.
  }
  ImGui::End();
  return chosen;
}

}  // namespace chess2d
