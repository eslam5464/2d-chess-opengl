#include "app/panel_parts.h"

#include <imgui.h>

namespace chess2d {

bool DrawBackButton() {
  // Escape closes an open list first, and the view only after that.
  const bool is_list_open = ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopupId);
  return ImGui::Button("Back to game", {-1, 0}) ||
         (!is_list_open && ImGui::IsKeyPressed(ImGuiKey_Escape));
}

void DrawHeading(const char* text) {
  ImGui::Spacing();
  ImGui::SeparatorText(text);
}

void DrawHint(const char* text) {
  const float gap = ImGui::GetStyle().ItemSpacing.y;
  ImGui::SetCursorPosY(ImGui::GetCursorPosY() - gap / 2);
  ImGui::TextDisabled("%s", text);
  ImGui::Dummy({0, gap / 2});
}

}  // namespace chess2d
