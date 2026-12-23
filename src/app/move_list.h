#ifndef CHESS2D_APP_MOVE_LIST_H_
#define CHESS2D_APP_MOVE_LIST_H_

#include <cstddef>
#include <optional>

#include "core/game.h"
#include "core/move.h"

namespace chess2d {

// The list of all moves in the side panel. It shows pictures and squares
// instead of chess notation, and explains the move under the mouse in words.
class MoveList {
 public:
  // Fills the rest of the current panel, except for `room_below`. Returns the
  // move that the mouse rests on.
  std::optional<Move> Draw(const Game& game, float room_below);

 private:
  // How many moves the list had last time. When it grows, scroll to the end.
  std::size_t moves_drawn_ = 0;
};

}  // namespace chess2d

#endif  // CHESS2D_APP_MOVE_LIST_H_
