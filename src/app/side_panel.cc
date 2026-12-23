#include "app/side_panel.h"

#include <imgui.h>

#include <algorithm>
#include <iterator>
#include <string>
#include <vector>

#include "app/piece_picture.h"
#include "core/castling.h"
#include "core/material.h"
#include "core/move_generation.h"

namespace chess2d {
namespace {

// The status is larger than the other text.
constexpr float kStatusTextScale = 1.3F;
// Enough for the longest message.
constexpr float kStatusLines = 2;

constexpr int kButtonsPerRow = 3;
// How far apart captured pieces are, compared to their size.
constexpr float kCaptureSpacing = 0.8F;
// Measured in lines of text.
constexpr float kArrowLength = 0.8F;
constexpr float kWordGap = 0.3F;
// Fractions of the arrow's length and of its head.
constexpr float kArrowHead = 0.5F;
constexpr float kArrowThickness = 0.25F;

constexpr ImGuiTableFlags kMoveTable = ImGuiTableFlags_ScrollY |
                                       ImGuiTableFlags_RowBg |
                                       ImGuiTableFlags_SizingStretchProp;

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

// Draws one of the buttons that share a row, and stays on that row.
bool RowButton(const char* label) {
  const float gap = ImGui::GetStyle().ItemSpacing.x;
  const float width =
      (ImGui::GetWindowSize().x - 2 * ImGui::GetStyle().WindowPadding.x -
       (kButtonsPerRow - 1) * gap) /
      kButtonsPerRow;
  const bool pressed = ImGui::Button(label, {width, 0});
  ImGui::SameLine();
  return pressed;
}

PanelAction DrawButtons(bool can_undo) {
  PanelAction action = PanelAction::kNone;
  if (RowButton("New game")) action = PanelAction::kNewGame;
  ImGui::BeginDisabled(!can_undo);
  if (RowButton("Undo")) action = PanelAction::kUndo;
  ImGui::EndDisabled();
  if (RowButton("Flip")) action = PanelAction::kFlipBoard;
  ImGui::NewLine();
  return action;
}

void DrawFrameRate(const FrameRate& frame_rate) {
  const std::string fps = std::to_string(frame_rate.fps());
  // Nothing is drawn between moves, so the last speed is the useful one.
  const std::string text =
      frame_rate.is_moving() ? fps : "0 (last move " + fps + ")";
  ImGui::SameLine();
  ImGui::TextUnformatted(text.c_str());
}

void DrawSettings(const FrameRate& frame_rate, Settings& settings) {
  ImGui::Checkbox("Show square names", &settings.show_square_names);

  // In the order of FpsLimit.
  constexpr const char* limits[] = {"Match screen", "Unlimited", "60", "30"};
  int chosen = static_cast<int>(settings.fps_limit);
  ImGui::AlignTextToFramePadding();
  ImGui::TextUnformatted("FPS limit");
  ImGui::SameLine();
  ImGui::SetNextItemWidth(-1);
  if (ImGui::Combo("##FPS limit", &chosen, limits,
                   static_cast<int>(std::size(limits)))) {
    settings.fps_limit = static_cast<FpsLimit>(chosen);
  }

  ImGui::Checkbox("Show FPS", &settings.show_fps);
  if (settings.show_fps) DrawFrameRate(frame_rate);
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
  const std::string lead_text = lead > 0 ? "+" + std::to_string(lead) : "";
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
  ImGui::TextUnformatted(lead_text.c_str());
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

// Describes a move without chess notation: a picture of the piece, where it
// came from and where it went. The notation appears under the mouse.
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
  if (ImGui::IsItemHovered()) {
    ImGui::SetTooltip("Chess notation: %s", played.notation.c_str());
  }
}

}  // namespace

PanelAction SidePanel::Draw(const Game& game, const FrameRate& frame_rate,
                            Settings& settings, Point top_left, Size size) {
  ImGui::SetNextWindowPos({top_left.x, top_left.y});
  ImGui::SetNextWindowSize(
      {static_cast<float>(size.width), static_cast<float>(size.height)});
  ImGui::Begin("Side panel", nullptr,
               ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove);

  DrawStatus(game);
  const PanelAction action = DrawButtons(!game.history().empty());
  DrawSettings(frame_rate, settings);
  DrawCaptures(game, Color::kWhite);
  DrawCaptures(game, Color::kBlack);
  DrawMoves(game);
  ImGui::End();
  return action;
}

void SidePanel::DrawMoves(const Game& game) {
  // BeginTable() returns false when there is no room to draw anything.
  if (!ImGui::BeginTable("Moves", 3, kMoveTable)) return;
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
  }
  if (moves.size() > moves_drawn_) ImGui::SetScrollHereY(1.0F);
  moves_drawn_ = moves.size();
  ImGui::EndTable();
}

}  // namespace chess2d
