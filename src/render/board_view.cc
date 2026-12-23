#include "render/board_view.h"

#include <glad/gl.h>

#include <utility>

#include "render/mesh.h"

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
                     const std::vector<Square>& lifted,
                     const BoardLayout& layout, Size framebuffer) {
  glViewport(0, 0, framebuffer.width, framebuffer.height);
  glClearColor(kBackground.red, kBackground.green, kBackground.blue, 1.0F);
  glClear(GL_COLOR_BUFFER_BIT);

  shader_->Use();
  shader_->SetSize("framebuffer_size", framebuffer);
  triangles_.Draw(BuildBoardMesh(position, highlights, lifted, layout));
}

}  // namespace chess2d
