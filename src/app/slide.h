#ifndef CHESS2D_APP_SLIDE_H_
#define CHESS2D_APP_SLIDE_H_

#include <chrono>
#include <vector>

#include "core/move.h"
#include "core/square.h"
#include "render/board_layout.h"
#include "render/geometry.h"

namespace chess2d {

// A piece that is not standing on its square at the moment.
struct LiftedPiece {
  // Where the piece is according to the position.
  Square square;
  // Where to draw it, as the top left corner of a square.
  Point top_left;
};

// Moves pieces smoothly from one square to another for a short time. The game
// itself has already changed; this only affects the picture.
class Slide {
 public:
  // Starts moving these pieces, and drops any slide that is still running.
  void Start(std::vector<Move> moves);

  // Returns every piece that is still on its way.
  std::vector<LiftedPiece> Pieces(const BoardLayout& layout) const;

  bool is_running() const;

 private:
  std::vector<Move> moves_;
  std::chrono::steady_clock::time_point start_;
};

}  // namespace chess2d

#endif  // CHESS2D_APP_SLIDE_H_
