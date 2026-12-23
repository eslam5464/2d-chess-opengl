#include "app/new_game_view.h"

#include <imgui.h>

#include "app/panel_parts.h"

namespace chess2d {
namespace {

const char* HintFor(Level level) {
  switch (level) {
    case Level::kEasy:
      return "Careless, for beginners";
    case Level::kMedium:
      return "Sees simple traps";
    case Level::kHard:
      return "Thinks as far as it can";
  }
  return "";
}

void DrawLevel(const char* label, Level level, Level& chosen) {
  if (ImGui::RadioButton(label, chosen == level)) chosen = level;
}

}  // namespace

NewGameChoice DrawNewGameView(GameSetup& setup) {
  if (DrawBackButton()) return NewGameChoice::kBack;

  DrawHeading("Play against");
  if (ImGui::RadioButton("Computer", setup.computer.has_value()) &&
      !setup.computer) {
    setup.computer = Color::kBlack;
  }
  ImGui::SameLine();
  if (ImGui::RadioButton("A person", !setup.computer)) setup.computer.reset();

  // Grey instead of hidden, so that nothing moves away from the mouse.
  ImGui::BeginDisabled(!setup.computer);
  DrawHeading("You play");
  if (ImGui::RadioButton("White", setup.computer == Color::kBlack)) {
    setup.computer = Color::kBlack;
  }
  ImGui::SameLine();
  if (ImGui::RadioButton("Black", setup.computer == Color::kWhite)) {
    setup.computer = Color::kWhite;
  }

  DrawHeading("Level");
  DrawLevel("Easy", Level::kEasy, setup.level);
  ImGui::SameLine();
  DrawLevel("Medium", Level::kMedium, setup.level);
  ImGui::SameLine();
  DrawLevel("Hard", Level::kHard, setup.level);
  DrawHint(HintFor(setup.level));
  ImGui::EndDisabled();

  ImGui::Spacing();
  return ImGui::Button("Start game", {-1, 0}) ? NewGameChoice::kStart
                                              : NewGameChoice::kNone;
}

}  // namespace chess2d
