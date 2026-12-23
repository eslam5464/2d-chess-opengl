#ifndef CHESS2D_CORE_OUTCOME_H_
#define CHESS2D_CORE_OUTCOME_H_

#include <vector>

#include "core/move.h"
#include "core/position.h"

namespace chess2d {

enum class Outcome {
  kOngoing,
  kCheckmate,
  kStalemate,
  kFiftyMoveRule,
  kThreefoldRepetition,
  kInsufficientMaterial,
};

// Reports whether the game ends in this position, and why. `legal_moves` must
// be LegalMoves(position); callers usually need them too. This cannot see
// repetitions, because they depend on earlier positions.
Outcome OutcomeWithoutHistory(const Position& position,
                              const std::vector<Move>& legal_moves);

// Compares positions the way the repetition rule does: the same pieces, the
// same side to move, and the same possible moves. Move counters do not matter.
bool IsSameForRepetition(const Position& a, const Position& b);

}  // namespace chess2d

#endif  // CHESS2D_CORE_OUTCOME_H_
