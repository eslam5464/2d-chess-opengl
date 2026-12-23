#include "render/board_mesh.h"

#include <algorithm>

#include "render/piece_mesh.h"

namespace chess2d {
namespace {

constexpr Rgb kLightSquare = {0.93F, 0.89F, 0.80F};

// Marks a square by mixing a colour into it, so light and dark squares stay
// different. A strength of 1 hides the square's own colour.
struct Tint {
  Rgb color;
  float strength;
};
constexpr Tint kInspected = {{0.20F, 0.48F, 0.92F}, 0.70F};
constexpr Tint kLastMove = {{0.95F, 0.80F, 0.25F}, 0.45F};
constexpr Tint kSelected = {{0.98F, 0.65F, 0.10F}, 0.75F};
constexpr Tint kCheck = {{0.88F, 0.18F, 0.15F}, 0.75F};
constexpr Tint kTarget = {{0.08F, 0.22F, 0.16F}, 0.55F};

// Fractions of a square.
constexpr float kMoveMarkSize = 0.15F;
constexpr float kCaptureMarkSize = 0.24F;

Rgb Apply(const Tint& tint, Rgb base) {
  const auto mix = [&tint](float from, float to) {
    return from + (to - from) * tint.strength;
  };
  return {mix(base.red, tint.color.red), mix(base.green, tint.color.green),
          mix(base.blue, tint.color.blue)};
}

// Reports whether a move starts or ends on this square.
bool IsPartOf(const std::optional<Move>& move, Square square) {
  return move && (square == move->from || square == move->to);
}

// Returns the colour of a square, including at most one highlight. The most
// urgent one wins.
Rgb SquareColor(Square square, const Highlights& highlights) {
  const Rgb color = square.is_dark() ? kDarkSquare : kLightSquare;
  if (IsPartOf(highlights.inspected_move, square)) {
    return Apply(kInspected, color);
  }
  if (square == highlights.selected) return Apply(kSelected, color);
  if (square == highlights.check) return Apply(kCheck, color);
  if (IsPartOf(highlights.last_move, square)) return Apply(kLastMove, color);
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

// Marks a square with an enemy piece in three corners, around the piece. The
// top left corner stays free for the name of the square.
void AddCaptureMark(Mesh& mesh, Point corner, float size, Rgb color) {
  const float reach = size * kCaptureMarkSize;
  const float right = corner.x + size;
  const float bottom = corner.y + size;
  mesh.AddTriangle({right, corner.y}, {right - reach, corner.y},
                   {right, corner.y + reach}, color);
  mesh.AddTriangle({corner.x, bottom}, {corner.x + reach, bottom},
                   {corner.x, bottom - reach}, color);
  mesh.AddTriangle({right, bottom}, {right - reach, bottom},
                   {right, bottom - reach}, color);
}

bool Contains(const std::vector<Square>& squares, Square square) {
  return std::find(squares.begin(), squares.end(), square) != squares.end();
}

void AddSquare(Mesh& mesh, Square square, const Position& position,
               const Highlights& highlights, const std::vector<Square>& lifted,
               const BoardLayout& layout) {
  const Point corner = layout.TopLeft(square);
  const float size = layout.square_size();
  const Rgb color = SquareColor(square, highlights);
  mesh.AddRectangle(corner, {corner.x + size, corner.y + size}, color);

  const std::optional<Piece> piece = position.PieceAt(square);
  if (Contains(highlights.targets, square)) {
    const auto add_mark = piece ? AddCaptureMark : AddMoveMark;
    add_mark(mesh, corner, size, Apply(kTarget, color));
  }
  if (piece && !Contains(lifted, square)) AddPiece(mesh, *piece, corner, size);
}

}  // namespace

Mesh BuildBoardMesh(const Position& position, const Highlights& highlights,
                    const std::vector<Square>& lifted,
                    const BoardLayout& layout) {
  Mesh mesh;
  for (int rank = 0; rank < kBoardSize; ++rank) {
    for (int file = 0; file < kBoardSize; ++file) {
      AddSquare(mesh, *Square::At(file, rank), position, highlights, lifted,
                layout);
    }
  }
  return mesh;
}

}  // namespace chess2d
