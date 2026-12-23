#ifndef CHESS2D_APP_BOARD_OVERLAY_H_
#define CHESS2D_APP_BOARD_OVERLAY_H_

#include <string>
#include <vector>

#include "app/slide.h"
#include "core/position.h"
#include "render/board_layout.h"
#include "render/board_mesh.h"
#include "render/geometry.h"

namespace chess2d {

// Draws what lies on top of the board but behind the panels: the names of the
// squares and the pieces in the air. Later calls cover earlier ones. Use it
// between Gui::BeginFrame() and Gui::Render(), for one frame only.
class BoardOverlay {
 public:
  // `layout` measures in framebuffer pixels, while Dear ImGui uses window
  // units.
  BoardOverlay(const BoardLayout& layout, Size window, Size framebuffer);

  // Writes a to h below the board and 1 to 8 at its left.
  void DrawEdgeNames(Color bottom) const;

  // Writes the full name, such as "e4", on the selected square, on every square
  // where that piece can go, and on the squares of the inspected move.
  void DrawMoveNames(const Highlights& highlights) const;

  void DrawLiftedPieces(const Position& position,
                        const std::vector<LiftedPiece>& pieces) const;

 private:
  void DrawCenteredText(const std::string& text, Point center_pixel) const;
  Point ToWindowUnits(Point pixel) const;

  const BoardLayout& layout_;
  float units_per_pixel_;
  // In window units.
  float square_size_;
  float text_size_;
};

}  // namespace chess2d

#endif  // CHESS2D_APP_BOARD_OVERLAY_H_
