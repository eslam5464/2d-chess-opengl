#include "render/piece_mesh.h"

#include "render/piece_shapes.h"

namespace chess2d {
namespace {

struct PieceColors {
  Rgb fill;
  Rgb outline;
};
constexpr PieceColors kWhitePiece = {{0.99F, 0.98F, 0.95F},
                                     {0.15F, 0.16F, 0.18F}};
constexpr PieceColors kBlackPiece = {{0.17F, 0.18F, 0.21F},
                                     {0.90F, 0.88F, 0.82F}};

// Fractions of a square.
constexpr float kPieceSize = 0.72F;
// Smaller, because a pawn is the least of the pieces.
constexpr float kPawnSize = 0.62F;
constexpr float kOutlineWidth = 0.018F;

// Turns one shape into triangles. `bottom_left` and `size` are in pixels.
void AddShape(Mesh& mesh, const PieceShape& shape, Point bottom_left,
              float size, Rgb color) {
  // Shapes measure upwards, the window downwards.
  const auto at = [&](float x, float y) {
    return Point{bottom_left.x + x * size, bottom_left.y - y * size};
  };
  for (const Box& box : shape.boxes) {
    mesh.AddRectangle(at(box.left, box.bottom),
                      at(box.left + box.width, box.bottom + box.height), color);
  }
  for (const Corner& corner : shape.corners) {
    mesh.AddTriangle(at(corner.x, corner.y),
                     at(corner.x + corner.width, corner.y),
                     at(corner.x, corner.y + corner.height), color);
  }
}

}  // namespace

void AddPiece(Mesh& mesh, const Piece& piece, Point square, float square_size) {
  const PieceShape shape = ShapeOf(piece.type);
  const PieceColors& colors =
      piece.color == Color::kWhite ? kWhitePiece : kBlackPiece;
  const bool is_pawn = piece.type == PieceType::kPawn;
  const float size = square_size * (is_pawn ? kPawnSize : kPieceSize);
  // All pieces stand on the same line, whatever their size.
  const float side_margin = (square_size - size) / 2;
  const float bottom_margin = square_size * (1 - kPieceSize) / 2;
  const float outline = square_size * kOutlineWidth;
  const Point bottom_left = {square.x + side_margin,
                             square.y + square_size - bottom_margin};

  // Draw the shape in the outline colour, shifted a little in every direction,
  // and then once more on top in its own colour. What sticks out is the
  // outline.
  for (const float x : {-outline, 0.0F, outline}) {
    for (const float y : {-outline, 0.0F, outline}) {
      AddShape(mesh, shape, {bottom_left.x + x, bottom_left.y + y}, size,
               colors.outline);
    }
  }
  AddShape(mesh, shape, bottom_left, size, colors.fill);
}

}  // namespace chess2d
