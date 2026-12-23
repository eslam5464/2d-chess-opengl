#include "render/board_layout.h"

#include <algorithm>
#include <cmath>

namespace chess2d {
namespace {

// Empty space around the board, measured in squares.
constexpr float kMargin = 0.25F;

}  // namespace

BoardLayout::BoardLayout(Size framebuffer, Color bottom) : bottom_(bottom) {
  const auto width = static_cast<float>(framebuffer.width);
  const auto height = static_cast<float>(framebuffer.height);

  // Whole pixels keep the edges between squares sharp.
  square_size_ =
      std::floor(std::min(width, height) / (kBoardSize + 2 * kMargin));
  const float board_size = square_size_ * kBoardSize;
  origin_ = {std::floor((width - board_size) / 2),
             std::floor((height - board_size) / 2)};
}

std::optional<Square> BoardLayout::SquareAt(Point point) const {
  if (square_size_ <= 0) return std::nullopt;

  const int column =
      static_cast<int>(std::floor((point.x - origin_.x) / square_size_));
  const int row =
      static_cast<int>(std::floor((point.y - origin_.y) / square_size_));
  return bottom_ == Color::kWhite ? Square::At(column, kBoardSize - 1 - row)
                                  : Square::At(kBoardSize - 1 - column, row);
}

Point BoardLayout::TopLeft(Square square) const {
  const bool white_at_bottom = bottom_ == Color::kWhite;
  const int column =
      white_at_bottom ? square.file() : kBoardSize - 1 - square.file();
  const int row =
      white_at_bottom ? kBoardSize - 1 - square.rank() : square.rank();
  return {origin_.x + static_cast<float>(column) * square_size_,
          origin_.y + static_cast<float>(row) * square_size_};
}

Point ToFramebufferPixels(Point mouse, Size window, Size framebuffer) {
  // A minimized window has no size.
  if (window.width == 0 || window.height == 0) return {};
  return {mouse.x * static_cast<float>(framebuffer.width) /
              static_cast<float>(window.width),
          mouse.y * static_cast<float>(framebuffer.height) /
              static_cast<float>(window.height)};
}

}  // namespace chess2d
