#ifndef CHESS2D_CORE_CASTLING_H_
#define CHESS2D_CORE_CASTLING_H_

#include <optional>

#include "core/move.h"
#include "core/piece.h"

namespace chess2d {

// Returns the rook's part of castling, given the type of the piece that moved
// and its move. Returns nothing for every other move.
std::optional<Move> CastlingRookMove(PieceType moved, const Move& move);

}  // namespace chess2d

#endif  // CHESS2D_CORE_CASTLING_H_
