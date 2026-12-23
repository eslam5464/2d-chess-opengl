#ifndef CHESS2D_RENDER_MESH_H_
#define CHESS2D_RENDER_MESH_H_

#include <vector>

#include "render/geometry.h"

namespace chess2d {

// Each part runs from 0 (none) to 1 (full).
struct Rgb {
  float red = 0;
  float green = 0;
  float blue = 0;
};

// One corner of a triangle. The graphics card reads this memory directly, so
// the layout must match VertexBuffer.
struct Vertex {
  Point position;
  Rgb color;
};

// A list of coloured triangles, the only shape a graphics card can fill. Later
// triangles cover earlier ones.
class Mesh {
 public:
  void AddTriangle(Point a, Point b, Point c, Rgb color);

  // Adds a rectangle from two opposite corners, as two triangles.
  void AddRectangle(Point corner, Point opposite, Rgb color);

  const std::vector<Vertex>& vertices() const { return vertices_; }

 private:
  std::vector<Vertex> vertices_;
};

}  // namespace chess2d

#endif  // CHESS2D_RENDER_MESH_H_
