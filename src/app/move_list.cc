#include "app/move_list.h"

#include <imgui.h>

#include <string>
#include <vector>

#include "app/piece_picture.h"
#include "core/move_description.h"

namespace chess2d {
namespace {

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
  const MoveDescription description = DescribeMove(played);
  ImGui::TextWrapped("%s", description.sentence.c_str());
  for (const std::string& note : description.notes) {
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
  if (played.castling_rook) {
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

std::optional<Move> MoveList::Draw(const Game& game, float room_below) {
  // BeginTable() returns false when there is no room to draw anything.
  if (!ImGui::BeginTable("Moves", 3, kMoveTable, {0, -room_below})) {
    return std::nullopt;
  }
  ImGui::TableSetupColumn("Number", ImGuiTableColumnFlags_WidthStretch, 0.3F);
  ImGui::TableSetupColumn("White", ImGuiTableColumnFlags_WidthStretch, 1.0F);
  ImGui::TableSetupColumn("Black", ImGuiTableColumnFlags_WidthStretch, 1.0F);

  std::optional<Move> hovered;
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
      hovered = moves[i].move;
    }
  }
  if (moves.size() > moves_drawn_) ImGui::SetScrollHereY(1.0F);
  moves_drawn_ = moves.size();
  ImGui::EndTable();
  return hovered;
}

}  // namespace chess2d
