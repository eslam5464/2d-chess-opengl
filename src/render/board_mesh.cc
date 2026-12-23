#include "render/board_mesh.h"

#include <algorithm>

#include "render/piece_shapes.h"

namespace chess2d {
namespace {

constexpr Rgb kLightSquare = {0.93F, 0.89F, 0.80F};
constexpr Rgb kDarkSquare = {0.42F, 0.56F, 0.46F};

// Marks a square by mixing a colour into it, so light and dark squares stay
// different. A strength of 1 hides the square's own colour.
struct Tint {
  Rgb color;
  float strength;
};
constexpr Tint kLastMove = {{0.95F, 0.80F, 0.25F}, 0.45F};
constexpr Tint kSelected = {{0.98F, 0.65F, 0.10F}, 0.75F};
constexpr Tint kCheck = {{0.88F, 0.18F, 0.15F}, 0.75F};
constexpr Tint kTarget = {{0.08F, 0.22F, 0.16F}, 0.55F};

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
// Smaller, because a pawn and a rook otherwise look much alike.
constexpr float kPawnSize = 0.56F;
constexpr float kOutlineWidth = 0.018F;
constexpr float kMoveMarkSize = 0.15F;
constexpr float kCaptureMarkSize = 0.24F;

// Turns one piece into triangles. `bottom_left` and `size` are in pixels.
void AddPiece(Mesh& mesh, const PieceShape& shape, Point bottom_left,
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

// Draws the shape in the outline colour, shifted a little in every direction,
// and then once more on top in its own colour. What sticks out is the outline.
void AddOutlinedPiece(Mesh& mesh, const Piece& piece, Point square,
                      float square_size) {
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

  for (const float x : {-outline, 0.0F, outline}) {
    for (const float y : {-outline, 0.0F, outline}) {
      AddPiece(mesh, shape, {bottom_left.x + x, bottom_left.y + y}, size,
               colors.outline);
    }
  }
  AddPiece(mesh, shape, bottom_left, size, colors.fill);
}

Rgb Apply(const Tint& tint, Rgb base) {
  const auto mix = [&tint](float from, float to) {
    return from + (to - from) * tint.strength;
  };
  return {mix(base.red, tint.color.red), mix(base.green, tint.color.green),
          mix(base.blue, tint.color.blue)};
}

// Returns the colour of a square, including at most one highlight. The most
// urgent one wins.
Rgb SquareColor(Square square, const Highlights& highlights) {
  const Rgb color = square.is_dark() ? kDarkSquare : kLightSquare;
  if (square == highlights.selected) return Apply(kSelected, color);
  if (square == highlights.check) return Apply(kCheck, color);
  const std::optional<Move>& last = highlights.last_move;
  if (last && (square == last->from || square == last->to)) {
    return Apply(kLastMove, color);
  }
  return color;
}

// Marks an empty square with a diamond in the middle.
void AddMoveMark(Mesh& mesh, Point corner, float size, Rgb color) {
  const Point center = {corner.x + size / 2, corner.y + size / 2};
  const float reach = size * kMoveMarkSize;
  const Point left = {center.x - reach, center.y};
  const Point right = {center.x + reach, center.y};
  mesh.AddTriangle(left, {center.x, center.y - reach}, right, color);
  mesh.AddTriangle(left, {center.x, center.y + reach}, right, color);
}

// Marks a square with an enemy piece in all four corners, around the piece.
void AddCaptureMark(Mesh& mesh, Point corner, float size, Rgb color) {
  const float reach = size * kCaptureMarkSize;
  const float right = corner.x + size;
  const float bottom = corner.y + size;
  mesh.AddTriangle(corner, {corner.x + reach, corner.y},
                   {corner.x, corner.y + reach}, color);
  mesh.AddTriangle({right, corner.y}, {right - reach, corner.y},
                   {right, corner.y + reach}, color);
  mesh.AddTriangle({corner.x, bottom}, {corner.x + reach, bottom},
                   {corner.x, bottom - reach}, color);
  mesh.AddTriangle({right, bottom}, {right - reach, bottom},
                   {right, bottom - reach}, color);
}

void AddSquare(Mesh& mesh, Square square, const Position& position,
               const Highlights& highlights, const BoardLayout& layout) {
  const Point corner = layout.TopLeft(square);
  const float size = layout.square_size();
  const Rgb color = SquareColor(square, highlights);
  mesh.AddRectangle(corner, {corner.x + size, corner.y + size}, color);

  const std::optional<Piece> piece = position.PieceAt(square);
  const std::vector<Square>& targets = highlights.targets;
  if (std::find(targets.begin(), targets.end(), square) != targets.end()) {
    const auto add_mark = piece ? AddCaptureMark : AddMoveMark;
    add_mark(mesh, corner, size, Apply(kTarget, color));
  }
  if (piece) AddOutlinedPiece(mesh, *piece, corner, size);
}

}  // namespace

Mesh BuildBoardMesh(const Position& position, const Highlights& highlights,
                    const BoardLayout& layout) {
  Mesh mesh;
  for (int rank = 0; rank < kBoardSize; ++rank) {
    for (int file = 0; file < kBoardSize; ++file) {
      AddSquare(mesh, *Square::At(file, rank), position, highlights, layout);
    }
  }
  return mesh;
}

}  // namespace chess2d
