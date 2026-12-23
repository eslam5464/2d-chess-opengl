#ifndef CHESS2D_RENDER_GEOMETRY_H_
#define CHESS2D_RENDER_GEOMETRY_H_

namespace chess2d {

struct Size {
  int width = 0;
  int height = 0;
};

// A place in the window, measured from the top left corner like mouse
// positions. Whether the unit is a pixel depends on the function.
struct Point {
  float x = 0;
  float y = 0;
};

}  // namespace chess2d

#endif  // CHESS2D_RENDER_GEOMETRY_H_
