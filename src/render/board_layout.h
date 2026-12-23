#ifndef CHESS2D_RENDER_BOARD_LAYOUT_H_
#define CHESS2D_RENDER_BOARD_LAYOUT_H_

#include <optional>

#include "core/piece.h"
#include "core/square.h"
#include "render/geometry.h"

namespace chess2d {

// The smallest empty space around the board, measured in squares. The letters
// and numbers of the squares go there.
inline constexpr float kBoardMargin = 0.4F;

// Knows where each square of the board is inside the window. Drawing and
// clicking both use it, so a click always lands on the square the player sees.
//
// The board is always square, as large as fits, and centred. All measurements
// are in framebuffer pixels; use ToFramebufferPixels() for mouse positions.
class BoardLayout {
 public:
  // `bottom` is the side whose pieces start at the bottom of the window.
  BoardLayout(Size framebuffer, Color bottom);

  // Returns the square at a point, or nothing if the point is off the board.
  std::optional<Square> SquareAt(Point point) const;

  // Returns the top left corner of a square.
  Point TopLeft(Square square) const;

  Color bottom() const { return bottom_; }

  // Returns the length of one side of a square.
  float square_size() const { return square_size_; }

 private:
  Color bottom_;
  float square_size_;
  Point origin_;
};

// Converts a mouse position to framebuffer pixels. On high-density screens the
// mouse is reported in larger units than the pixels we draw.
Point ToFramebufferPixels(Point mouse, Size window, Size framebuffer);

}  // namespace chess2d

#endif  // CHESS2D_RENDER_BOARD_LAYOUT_H_
