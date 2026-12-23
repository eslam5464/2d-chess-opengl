#ifndef CHESS2D_AI_LEVEL_H_
#define CHESS2D_AI_LEVEL_H_

#include <cstdint>

#include "ai/best_move.h"

namespace chess2d {

// How well the computer plays.
enum class Level : std::uint8_t { kEasy, kMedium, kHard };

// Returns how much effort the computer makes at this level, and how careless it
// is. The seed makes games differ.
SearchLimits LimitsFor(Level level, std::uint32_t seed);

}  // namespace chess2d

#endif  // CHESS2D_AI_LEVEL_H_
