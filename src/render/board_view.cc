#include "render/board_view.h"

#include <glad/gl.h>

#include <algorithm>
#include <utility>

#include "render/mesh.h"
#include "render/piece_shapes.h"

namespace chess2d {
namespace {

// Converts pixels, counted from the top left, to OpenGL's own coordinates,
// which run from -1 to 1 with y pointing up.
constexpr const char* kVertexShader = R"(#version 330 core
layout(location = 0) in vec2 position;
layout(location = 1) in vec3 color;
uniform vec2 framebuffer_size;
out vec3 vertex_color;

void main() {
  vec2 scaled = position / framebuffer_size * 2.0 - 1.0;
  gl_Position = vec4(scaled.x, -scaled.y, 0.0, 1.0);
  vertex_color = color;
}
)";

constexpr const char* kFragmentShader = R"(#version 330 core
in vec3 vertex_color;
out vec4 pixel;

void main() {
  pixel = vec4(vertex_color, 1.0);
}
)";

constexpr Rgb kBackground = {0.13F, 0.16F, 0.20F};
constexpr Rgb kLightSquare = {0.93F, 0.89F, 0.80F};
constexpr Rgb kDarkSquare = {0.42F, 0.56F, 0.46F};

// Highlights are mixed into the colour of the square, so light and dark squares
// stay different.
constexpr Rgb kLastMove = {0.95F, 0.80F, 0.25F};
constexpr Rgb kSelected = {0.98F, 0.65F, 0.10F};
constexpr Rgb kCheck = {0.88F, 0.18F, 0.15F};
constexpr Rgb kTarget = {0.08F, 0.22F, 0.16F};
constexpr float kLastMoveStrength = 0.45F;
constexpr float kSelectedStrength = 0.75F;
constexpr float kCheckStrength = 0.75F;
constexpr float kTargetStrength = 0.55F;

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

// Returns a colour between two others: 0 gives `from` and 1 gives `to`.
Rgb Mix(Rgb from, Rgb to, float amount) {
  const auto mix = [amount](float a, float b) { return a + (b - a) * amount; };
  return {mix(from.red, to.red), mix(from.green, to.green),
          mix(from.blue, to.blue)};
}

// Returns the colour of a square, including at most one highlight. The most
// urgent one wins.
Rgb SquareColor(Square square, const Highlights& highlights) {
  const bool is_dark = (square.file() + square.rank()) % 2 == 0;  // As a1 is.
  const Rgb color = is_dark ? kDarkSquare : kLightSquare;
  if (square == highlights.selected) {
    return Mix(color, kSelected, kSelectedStrength);
  }
  if (square == highlights.check) return Mix(color, kCheck, kCheckStrength);
  const std::optional<Move>& last = highlights.last_move;
  if (last && (square == last->from || square == last->to)) {
    return Mix(color, kLastMove, kLastMoveStrength);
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
    add_mark(mesh, corner, size, Mix(color, kTarget, kTargetStrength));
  }
  if (piece) AddOutlinedPiece(mesh, *piece, corner, size);
}

Mesh BuildMesh(const Position& position, const Highlights& highlights,
               const BoardLayout& layout) {
  Mesh mesh;
  for (int rank = 0; rank < kBoardSize; ++rank) {
    for (int file = 0; file < kBoardSize; ++file) {
      AddSquare(mesh, *Square::At(file, rank), position, highlights, layout);
    }
  }
  return mesh;
}

}  // namespace

std::unique_ptr<BoardView> BoardView::Create(std::string& error) {
  std::unique_ptr<ShaderProgram> shader =
      ShaderProgram::Create(kVertexShader, kFragmentShader, error);
  if (shader == nullptr) return nullptr;
  return std::unique_ptr<BoardView>(new BoardView(std::move(shader)));
}

BoardView::BoardView(std::unique_ptr<ShaderProgram> shader)
    : shader_(std::move(shader)) {}

void BoardView::Draw(const Position& position, const Highlights& highlights,
                     const BoardLayout& layout, Size framebuffer) {
  glViewport(0, 0, framebuffer.width, framebuffer.height);
  glClearColor(kBackground.red, kBackground.green, kBackground.blue, 1.0F);
  glClear(GL_COLOR_BUFFER_BIT);

  shader_->Use();
  shader_->SetSize("framebuffer_size", framebuffer);
  triangles_.Draw(BuildMesh(position, highlights, layout));
}

}  // namespace chess2d
