#include "app/board_overlay.h"

#include <imgui.h>

#include <cfloat>

#include "app/piece_picture.h"

namespace chess2d {
namespace {

constexpr ImU32 kEdgeColor = IM_COL32(200, 205, 212, 255);
constexpr ImU32 kMoveNameColor = IM_COL32(16, 26, 22, 255);

// Fractions of a square.
constexpr float kTextSize = 0.24F;
constexpr float kNameOffset = 0.04F;

}  // namespace

BoardOverlay::BoardOverlay(const BoardLayout& layout, Size window,
                           Size framebuffer)
    : layout_(layout),
      units_per_pixel_(framebuffer.width == 0
                           ? 0.0F
                           : static_cast<float>(window.width) /
                                 static_cast<float>(framebuffer.width)),
      square_size_(layout.square_size() * units_per_pixel_),
      text_size_(square_size_ * kTextSize) {}

void BoardOverlay::DrawEdgeNames() const {
  const float size = layout_.square_size();
  const float margin = size * kBoardMargin;
  // The names stay below and at the left when the board is turned.
  const bool white_at_bottom = layout_.bottom() == Color::kWhite;
  const int bottom_rank = white_at_bottom ? 0 : kBoardSize - 1;
  const int left_file = white_at_bottom ? 0 : kBoardSize - 1;
  for (int i = 0; i < kBoardSize; ++i) {
    const Square below = *Square::At(i, bottom_rank);
    const Point file_corner = layout_.TopLeft(below);
    DrawCenteredText(
        below.Name().substr(0, 1),
        {file_corner.x + size / 2, file_corner.y + size + margin / 2});

    const Square beside = *Square::At(left_file, i);
    const Point rank_corner = layout_.TopLeft(beside);
    DrawCenteredText(beside.Name().substr(1),
                     {rank_corner.x - margin / 2, rank_corner.y + size / 2});
  }
}

void BoardOverlay::DrawMoveNames(const Highlights& highlights) const {
  std::vector<Square> squares = highlights.targets;
  if (highlights.selected) squares.push_back(*highlights.selected);
  if (const std::optional<Move>& move = highlights.inspected_move) {
    squares.push_back(move->from);
    squares.push_back(move->to);
  }
  const float offset = square_size_ * kNameOffset;
  for (const Square square : squares) {
    const Point corner = ToWindowUnits(layout_.TopLeft(square));
    ImGui::GetBackgroundDrawList()->AddText(
        ImGui::GetFont(), text_size_, {corner.x + offset, corner.y + offset},
        kMoveNameColor, square.Name().c_str());
  }
}

void BoardOverlay::DrawLiftedPieces(
    const Position& position, const std::vector<LiftedPiece>& pieces) const {
  for (const LiftedPiece& lifted : pieces) {
    const std::optional<Piece> piece = position.PieceAt(lifted.square);
    if (!piece) continue;
    DrawPiece(*ImGui::GetBackgroundDrawList(), *piece,
              ToWindowUnits(lifted.top_left), square_size_);
  }
}

void BoardOverlay::DrawCenteredText(const std::string& text,
                                    Point center_pixel) const {
  ImFont* font = ImGui::GetFont();
  const ImVec2 size =
      font->CalcTextSizeA(text_size_, FLT_MAX, 0.0F, text.c_str());
  const Point center = ToWindowUnits(center_pixel);
  ImGui::GetBackgroundDrawList()->AddText(
      font, text_size_, {center.x - size.x / 2, center.y - size.y / 2},
      kEdgeColor, text.c_str());
}

Point BoardOverlay::ToWindowUnits(Point pixel) const {
  return {pixel.x * units_per_pixel_, pixel.y * units_per_pixel_};
}

}  // namespace chess2d
