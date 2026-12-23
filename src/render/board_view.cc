#include "render/board_view.h"

#include <glad/gl.h>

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

Mesh BuildMesh(const Position& position, const BoardLayout& layout) {
  Mesh mesh;
  const float size = layout.square_size();
  for (int rank = 0; rank < kBoardSize; ++rank) {
    for (int file = 0; file < kBoardSize; ++file) {
      const Square square = *Square::At(file, rank);
      const Point corner = layout.TopLeft(square);
      const bool is_dark = (file + rank) % 2 == 0;  // a1 is dark.
      mesh.AddRectangle(corner, {corner.x + size, corner.y + size},
                        is_dark ? kDarkSquare : kLightSquare);
      if (const std::optional<Piece> piece = position.PieceAt(square)) {
        AddOutlinedPiece(mesh, *piece, corner, size);
      }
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

void BoardView::Draw(const Position& position, const BoardLayout& layout,
                     Size framebuffer) {
  glViewport(0, 0, framebuffer.width, framebuffer.height);
  glClearColor(kBackground.red, kBackground.green, kBackground.blue, 1.0F);
  glClear(GL_COLOR_BUFFER_BIT);

  shader_->Use();
  shader_->SetSize("framebuffer_size", framebuffer);
  triangles_.Draw(BuildMesh(position, layout));
}

}  // namespace chess2d
