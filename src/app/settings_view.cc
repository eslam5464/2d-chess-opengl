#include "app/settings_view.h"

#include <imgui.h>

#include <algorithm>
#include <iterator>

#include "app/panel_parts.h"

namespace chess2d {
namespace {

struct FpsChoice {
  const char* label;
  FpsLimit limit;
};
constexpr FpsChoice kFpsChoices[] = {{"Match screen", FpsLimit::kMatchScreen},
                                     {"Unlimited", FpsLimit::kUnlimited},
                                     {"60", FpsLimit::k60},
                                     {"30", FpsLimit::k30}};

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
  const auto* chosen = std::find_if(
      std::begin(kFpsChoices), std::end(kFpsChoices),
      [limit](const FpsChoice& choice) { return choice.limit == limit; });
  ImGui::AlignTextToFramePadding();
  ImGui::TextUnformatted("FPS limit");
  ImGui::SameLine();
  ImGui::SetNextItemWidth(-1);
  if (!ImGui::BeginCombo("##FPS limit", chosen->label)) return;
  for (const FpsChoice& choice : kFpsChoices) {
    if (ImGui::Selectable(choice.label, choice.limit == limit)) {
      limit = choice.limit;
    }
  }
  ImGui::EndCombo();
}

}  // namespace

void DrawSettingsView(Settings& settings) {
  DrawHeading("Board");
  DrawSwitch("Show square names", settings.show_square_names,
             "a to h and 1 to 8");
  DrawSwitch("Slide pieces", settings.slide_pieces,
             "Turn off to stop movement");

  DrawHeading("Performance");
  DrawFpsLimit(settings.fps_limit);
  DrawHint("A lower limit saves power");
  DrawSwitch("Show FPS", settings.show_fps, "Pictures drawn per second");
}

}  // namespace chess2d
