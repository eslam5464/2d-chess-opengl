#ifndef CHESS2D_AI_BEST_MOVE_H_
#define CHESS2D_AI_BEST_MOVE_H_

#include <chrono>
#include <cstdint>
#include <optional>
#include <stop_token>

#include "core/game.h"
#include "core/move.h"

namespace chess2d {

// How much effort BestMove() may spend, and how careless it is.
struct SearchLimits {
  // How many moves to look ahead, counting both sides. Captures at the end are
  // always followed further.
  int depth = 1;
  // When to stop looking deeper and answer with the best move found so far.
  // Empty means no limit.
  std::optional<std::chrono::milliseconds> time = {};
  // Any move is good enough if it is at most this much worse than the best,
  // in hundredths of a pawn. It makes games differ from each other.
  int tolerance = 0;
  // Decides which of the good enough moves is chosen.
  std::uint32_t seed = 0;
};

// Returns a good move for the side to move, or nothing if there is no legal
// one. This can take long, so run it outside the main thread. It returns soon
// after `stop` is requested; the move is then legal but may be bad.
std::optional<Move> BestMove(const Game& game, const SearchLimits& limits,
                             const std::stop_token& stop = {});

}  // namespace chess2d

#endif  // CHESS2D_AI_BEST_MOVE_H_
