#ifndef CHESS2D_RENDER_VERTEX_BUFFER_H_
#define CHESS2D_RENDER_VERTEX_BUFFER_H_

#include "render/mesh.h"

namespace chess2d {

// Owns memory on the graphics card that holds triangles, and the description of
// how to read it. Needs an open Window for its whole life.
class VertexBuffer {
 public:
  VertexBuffer();
  ~VertexBuffer();
  VertexBuffer(const VertexBuffer&) = delete;
  VertexBuffer& operator=(const VertexBuffer&) = delete;

  // Copies the mesh to the graphics card and draws it in one call, using the
  // shader program that is in use.
  void Draw(const Mesh& mesh);

 private:
  unsigned int buffer_ = 0;
  // OpenGL calls this a "vertex array object". It holds no vertices, only the
  // description of the buffer's layout.
  unsigned int layout_ = 0;
};

}  // namespace chess2d

#endif  // CHESS2D_RENDER_VERTEX_BUFFER_H_
