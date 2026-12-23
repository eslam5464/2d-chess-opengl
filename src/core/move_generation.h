#ifndef CHESS2D_CORE_MOVE_GENERATION_H_
#define CHESS2D_CORE_MOVE_GENERATION_H_

#include <vector>

#include "core/move.h"
#include "core/position.h"

namespace chess2d {

// Returns every legal move for the side to move. Moves that would leave that
// side's own king in check are excluded. Empty means checkmate or stalemate;
// use IsInCheck() to tell them apart.
std::vector<Move> LegalMoves(const Position& position);

// Reports whether the given side's king is under attack.
bool IsInCheck(const Position& position, Color color);

}  // namespace chess2d

#endif  // CHESS2D_CORE_MOVE_GENERATION_H_
