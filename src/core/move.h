#ifndef CHESS2D_CORE_MOVE_H_
#define CHESS2D_CORE_MOVE_H_

#include <optional>

#include "core/piece.h"
#include "core/square.h"

namespace chess2d {

// One move of a piece. Castling is written as the king's move, for example e1
// to g1; the rook follows by itself.
struct Move {
  Square from;
  Square to;
  // The piece a pawn becomes on the last rank. Empty for every other move.
  std::optional<PieceType> promotion;

  bool operator==(const Move&) const = default;
};

}  // namespace chess2d

#endif  // CHESS2D_CORE_MOVE_H_
