#include "core/material.h"

namespace chess2d {

int PieceValue(PieceType type) {
  switch (type) {
    case PieceType::kPawn:
      return 1;
    case PieceType::kKnight:
    case PieceType::kBishop:
      return 3;
    case PieceType::kRook:
      return 5;
    case PieceType::kQueen:
      return 9;
    case PieceType::kKing:
      return 0;
  }
  return 0;
}

int MaterialLead(const Position& position, Color color) {
  int lead = 0;
  for (const std::optional<Piece>& piece : position.board()) {
    if (!piece) continue;
    const int value = PieceValue(piece->type);
    lead += piece->color == color ? value : -value;
  }
  return lead;
}

}  // namespace chess2d
