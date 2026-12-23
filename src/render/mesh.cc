#include "render/mesh.h"

namespace chess2d {

void Mesh::AddTriangle(Point a, Point b, Point c, Rgb color) {
  vertices_.push_back({a, color});
  vertices_.push_back({b, color});
  vertices_.push_back({c, color});
}

void Mesh::AddRectangle(Point corner, Point opposite, Rgb color) {
  const Point other = {opposite.x, corner.y};
  const Point other_opposite = {corner.x, opposite.y};
  AddTriangle(corner, other, opposite, color);
  AddTriangle(corner, opposite, other_opposite, color);
}

}  // namespace chess2d
