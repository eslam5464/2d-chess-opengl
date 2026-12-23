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

// Returns the legal moves of the piece on `from`. Empty if it cannot move, or
// if no piece of the side to move is there.
std::vector<Move> LegalMovesFrom(const Position& position, Square from);

// Reports whether the given side's king is under attack.
bool IsInCheck(const Position& position, Color color);

}  // namespace chess2d

#endif  // CHESS2D_CORE_MOVE_GENERATION_H_
