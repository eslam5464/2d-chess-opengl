#include "app/settings_view.h"

#include <imgui.h>

#include <iterator>

namespace chess2d {
namespace {

void DrawHeading(const char* text) {
  ImGui::Spacing();
  ImGui::SeparatorText(text);
}

// Explains the setting above it. The gap above is small and the one below
// large, to show which setting it belongs to.
void DrawHint(const char* text) {
  const float gap = ImGui::GetStyle().ItemSpacing.y;
  ImGui::SetCursorPosY(ImGui::GetCursorPosY() - gap / 2);
  ImGui::TextDisabled("%s", text);
  ImGui::Dummy({0, gap / 2});
}

// Draws a switch with its explanation in line with its name.
void DrawSwitch(const char* label, bool& value, const char* hint) {
  ImGui::Checkbox(label, &value);
  const float indent =
      ImGui::GetFrameHeight() + ImGui::GetStyle().ItemInnerSpacing.x;
  ImGui::Indent(indent);
  DrawHint(hint);
  ImGui::Unindent(indent);
}

void DrawFpsLimit(FpsLimit& limit) {
  // In the order of FpsLimit.
  constexpr const char* names[] = {"Match screen", "Unlimited", "60", "30"};
  int chosen = static_cast<int>(limit);
  ImGui::AlignTextToFramePadding();
  ImGui::TextUnformatted("FPS limit");
  ImGui::SameLine();
  ImGui::SetNextItemWidth(-1);
  if (ImGui::Combo("##FPS limit", &chosen, names,
                   static_cast<int>(std::size(names)))) {
    limit = static_cast<FpsLimit>(chosen);
  }
}

}  // namespace

bool DrawSettingsView(Settings& settings) {
  // Escape closes an open list first, and the settings only after that.
  const bool is_list_open = ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopupId);
  const bool wants_back =
      ImGui::Button("Back to game", {-1, 0}) ||
      (!is_list_open && ImGui::IsKeyPressed(ImGuiKey_Escape));

  DrawHeading("Board");
  DrawSwitch("Show square names", settings.show_square_names,
             "a to h and 1 to 8");
  DrawSwitch("Slide pieces", settings.slide_pieces,
             "Turn off to stop movement");

  DrawHeading("Performance");
  DrawFpsLimit(settings.fps_limit);
  DrawHint("A lower limit saves power");
  DrawSwitch("Show FPS", settings.show_fps, "Pictures drawn per second");
  return wants_back;
}

}  // namespace chess2d
