#ifndef CHESS2D_CORE_NAMES_H_
#define CHESS2D_CORE_NAMES_H_

#include <string>

#include "core/piece.h"

namespace chess2d {

// Return the English name, such as "White" or "bishop".
std::string NameOf(Color color);
std::string NameOf(PieceType type);

}  // namespace chess2d

#endif  // CHESS2D_CORE_NAMES_H_
