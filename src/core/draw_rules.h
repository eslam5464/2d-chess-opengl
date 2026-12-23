#ifndef CHESS2D_CORE_DRAW_RULES_H_
#define CHESS2D_CORE_DRAW_RULES_H_

#include "core/position.h"

namespace chess2d {

// Fifty moves by each side, compared to Position::halfmove_clock().
inline constexpr int kFiftyMoveRuleHalfmoves = 100;

// Compares positions the way the repetition rule does: the same pieces, the
// same side to move, and the same possible moves. Move counters do not matter.
bool IsSameForRepetition(const Position& a, const Position& b);

// Reports whether no series of moves could lead to checkmate: only kings, one
// extra knight or bishop, or any bishops that all stand on the same colour.
bool HasInsufficientMaterial(const Position& position);

}  // namespace chess2d

#endif  // CHESS2D_CORE_DRAW_RULES_H_
