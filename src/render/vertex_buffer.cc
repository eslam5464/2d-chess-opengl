#include "render/vertex_buffer.h"

#include <glad/gl.h>

#include <cstddef>

namespace chess2d {
namespace {

// These match the "location" numbers in the vertex shader.
constexpr GLuint kPositionLocation = 0;
constexpr GLuint kColorLocation = 1;

// Tells OpenGL where one shader input is inside each Vertex.
void DescribeInput(GLuint location, GLint float_count, std::size_t offset) {
  // OpenGL takes the offset as a pointer, for historical reasons.
  // NOLINTNEXTLINE(performance-no-int-to-ptr)
  const void* offset_pointer = reinterpret_cast<const void*>(offset);
  glVertexAttribPointer(location, float_count, GL_FLOAT, GL_FALSE,
                        sizeof(Vertex), offset_pointer);
  glEnableVertexAttribArray(location);
}

}  // namespace

VertexBuffer::VertexBuffer() {
  glGenVertexArrays(1, &layout_);
  glGenBuffers(1, &buffer_);

  glBindVertexArray(layout_);
  glBindBuffer(GL_ARRAY_BUFFER, buffer_);
  DescribeInput(kPositionLocation, 2, offsetof(Vertex, position));
  DescribeInput(kColorLocation, 3, offsetof(Vertex, color));
}

VertexBuffer::~VertexBuffer() {
  glDeleteBuffers(1, &buffer_);
  glDeleteVertexArrays(1, &layout_);
}

void VertexBuffer::Draw(const Mesh& mesh) {
  const std::vector<Vertex>& vertices = mesh.vertices();
  glBindVertexArray(layout_);
  glBindBuffer(GL_ARRAY_BUFFER, buffer_);
  glBufferData(GL_ARRAY_BUFFER,
               static_cast<GLsizeiptr>(vertices.size() * sizeof(Vertex)),
               vertices.data(), GL_STREAM_DRAW);
  glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(vertices.size()));
}

}  // namespace chess2d
