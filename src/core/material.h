#ifndef CHESS2D_CORE_MATERIAL_H_
#define CHESS2D_CORE_MATERIAL_H_

#include "core/piece.h"
#include "core/position.h"

namespace chess2d {

// Returns the usual value of a piece, counted in pawns. A king has none,
// because it is never captured.
int PieceValue(PieceType type);

// Returns how many points this side's pieces are worth more than the other's.
// Negative means it is behind.
int MaterialLead(const Position& position, Color color);

}  // namespace chess2d

#endif  // CHESS2D_CORE_MATERIAL_H_
