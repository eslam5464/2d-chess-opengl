#ifndef CHESS2D_CORE_MOVE_DESCRIPTION_H_
#define CHESS2D_CORE_MOVE_DESCRIPTION_H_

#include <string>
#include <vector>

#include "core/move.h"
#include "core/position.h"

namespace chess2d {

// A move in plain English, for players who do not know chess notation.
struct MoveDescription {
  // What happened, such as "White bishop takes knight on f3".
  std::string sentence;
  // Explanations of special moves, check and checkmate. Usually empty.
  std::vector<std::string> notes;
};

// Describes a legal move that is about to be played in this position.
MoveDescription DescribeMove(const Position& before, const Move& move);

}  // namespace chess2d

#endif  // CHESS2D_CORE_MOVE_DESCRIPTION_H_
