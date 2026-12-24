#ifndef CHESS2D_CORE_MOVE_DESCRIPTION_H_
#define CHESS2D_CORE_MOVE_DESCRIPTION_H_

#include <string>
#include <vector>

#include "core/played_move.h"

namespace chess2d {

// A move in plain English, for players who do not know chess notation.
struct MoveDescription {
  // What happened, such as "White bishop takes knight on f3".
  std::string sentence;
  // Explanations of special moves, check and checkmate. Usually empty.
  std::vector<std::string> notes;
};

MoveDescription DescribeMove(const PlayedMove& played);

}  // namespace chess2d

#endif  // CHESS2D_CORE_MOVE_DESCRIPTION_H_
