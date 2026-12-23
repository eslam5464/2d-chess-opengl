#include "ai/level.h"

namespace chess2d {

using std::chrono::milliseconds;

SearchLimits LimitsFor(Level level, std::uint32_t seed) {
  // The depths of the first two are reached long before the time is over. It
  // only protects players with a slow computer from waiting.
  switch (level) {
    case Level::kEasy:
      return {.depth = 1,
              .time = milliseconds(1000),
              .tolerance = 150,
              .seed = seed};
    case Level::kMedium:
      return {.depth = 3,
              .time = milliseconds(2000),
              .tolerance = 30,
              .seed = seed};
    case Level::kHard:
      return {.depth = 50,
              .time = milliseconds(2000),
              .tolerance = 10,
              .seed = seed};
  }
  return {};
}

}  // namespace chess2d
