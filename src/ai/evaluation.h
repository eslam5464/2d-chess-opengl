#ifndef CHESS2D_AI_EVALUATION_H_
#define CHESS2D_AI_EVALUATION_H_

#include "core/piece.h"
#include "core/position.h"

namespace chess2d {

// Returns what a piece is worth to the computer, in hundredths of a pawn. A
// king is worth nothing, because it is never captured.
int SearchValue(PieceType type);

// Guesses who is better without looking ahead, from the view of the side to
// move, in hundredths of a pawn. Counts the pieces and how well they stand.
int Evaluate(const Position& position);

}  // namespace chess2d

#endif  // CHESS2D_AI_EVALUATION_H_
