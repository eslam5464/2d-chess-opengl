#ifndef CHESS2D_CORE_NOTATION_H_
#define CHESS2D_CORE_NOTATION_H_

#include <string>

#include "core/played_move.h"
#include "core/position.h"

namespace chess2d {

// Writes a legal move the way chess books do, in standard algebraic notation:
// "e4", "Nbd7", "exd8=Q+" or "O-O". `before` is the position it is played in.
// Reads every fact in `played` except its notation.
std::string Notation(const Position& before, const PlayedMove& played);

}  // namespace chess2d

#endif  // CHESS2D_CORE_NOTATION_H_
