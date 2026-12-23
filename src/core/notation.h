#ifndef CHESS2D_CORE_NOTATION_H_
#define CHESS2D_CORE_NOTATION_H_

#include <string>

#include "core/move.h"
#include "core/position.h"

namespace chess2d {

// Writes a legal move the way chess books do, in standard algebraic notation:
// "e4", "Nbd7", "exd8=Q+" or "O-O". `before` is the position it is played in.
std::string Notation(const Position& before, const Move& move);

}  // namespace chess2d

#endif  // CHESS2D_CORE_NOTATION_H_
