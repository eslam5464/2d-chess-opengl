#ifndef CHESS2D_RENDER_PIECE_SHAPES_H_
#define CHESS2D_RENDER_PIECE_SHAPES_H_

#include <span>

#include "core/piece.h"

namespace chess2d {

// The pieces from the 2019 version, built from rectangles and right-angled
// triangles. Only the pawn has a new shape. Measurements are fractions of the
// piece's own size: (0, 0) is its bottom left corner and (1, 1) its top right.

struct Box {
  float left;
  float bottom;
  float width;
  float height;
};

// A triangle with its right angle at (x, y). The other two corners are `width`
// to the side and `height` up. Negative values go left and down.
struct Corner {
  float x;
  float y;
  float width;
  float height;
};

struct PieceShape {
  std::span<const Box> boxes;
  std::span<const Corner> corners;
};

PieceShape ShapeOf(PieceType type);

}  // namespace chess2d

#endif  // CHESS2D_RENDER_PIECE_SHAPES_H_
