#include "app/side_panel.h"

#include <imgui.h>

#include <algorithm>
#include <optional>
#include <string>
#include <vector>

#include "app/new_game_view.h"
#include "app/panel_parts.h"
#include "app/piece_picture.h"
#include "app/settings_view.h"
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

std::string TurnText(const Match& match, const GameSetup& setup) {
  if (match.WhoseTurn() == Turn::kComputer) return "Computer is thinking";
  const Position& position = match.game().position();
  const Color side = position.side_to_move();
  std::string text = setup.computer ? "Your move" : NameOf(side) + " to move";
  if (IsInCheck(position, side)) text += ", in check";
  return text;
}

std::string WinText(Color winner, const GameSetup& setup) {
  if (!setup.computer) return "Checkmate. " + NameOf(winner) + " wins.";
  return setup.computer == winner ? "Checkmate. The computer wins."
                                  : "Checkmate. You win!";
}

std::string StatusOf(const Match& match) {
  const std::optional<GameSetup>& setup = match.setup();
  if (!setup) return "Choose your opponent";

  const Game& game = match.game();
  const Color side = game.position().side_to_move();
  switch (game.GetOutcome()) {
    case Outcome::kOngoing:
      return TurnText(match, *setup);
    case Outcome::kCheckmate:
      return WinText(*game.Winner(), *setup);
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
void DrawStatus(const Match& match) {
  ImGui::PushFont(nullptr, ImGui::GetStyle().FontSizeBase * kStatusTextScale);
  const float height = kStatusLines * ImGui::GetTextLineHeightWithSpacing();
  ImGui::BeginChild("Status", {0, height});
  ImGui::TextWrapped("%s", StatusOf(match).c_str());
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

}  // namespace

PanelResult SidePanel::Draw(const Match& match, const FrameRate& frame_rate,
                            Settings& settings, Point top_left, Size size) {
  ImGui::SetNextWindowPos({top_left.x, top_left.y});
  ImGui::SetNextWindowSize(
      {static_cast<float>(size.width), static_cast<float>(size.height)});
  ImGui::Begin("Side panel", nullptr,
               ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove);

  DrawStatus(match);
  PanelResult result;
  const bool has_started = match.setup().has_value();
  const View view = has_started ? view_ : View::kNewGame;
  // Before the first game there is nothing to go back to.
  const bool goes_back = has_started && view != View::kGame && DrawBackButton();
  switch (view) {
    case View::kGame:
      result = DrawGameView(match, settings);
      break;
    case View::kNewGame:
      if (DrawNewGameView(next_setup_)) {
        result.new_game = next_setup_;
        view_ = View::kGame;
      }
      break;
    case View::kSettings:
      DrawSettingsView(settings);
      break;
  }
  if (goes_back) view_ = View::kGame;
  if (settings.show_fps) DrawFrameRate(frame_rate);
  ImGui::End();
  return result;
}

PanelResult SidePanel::DrawGameView(const Match& match,
                                    const Settings& settings) {
  PanelResult result;
  if (HalfButton("New game")) {
    // Offer the same kind of game again.
    next_setup_ = match.setup().value_or(GameSetup());
    view_ = View::kNewGame;
  }
  ImGui::SameLine();
  ImGui::BeginDisabled(!match.CanUndo());
  result.undo = HalfButton("Undo");
  ImGui::EndDisabled();
  result.flip_board = HalfButton("Flip board");
  ImGui::SameLine();
  if (HalfButton("Settings")) view_ = View::kSettings;

  DrawCaptures(match.game(), Color::kWhite);
  DrawCaptures(match.game(), Color::kBlack);
  // Leave room for the frame rate below the list.
  result.hovered_move = move_list_.Draw(
      match.game(),
      settings.show_fps ? ImGui::GetTextLineHeightWithSpacing() : 0);
  return result;
}

}  // namespace chess2d
