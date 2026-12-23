#include "core/names.h"

namespace chess2d {

std::string NameOf(Color color) {
  return color == Color::kWhite ? "White" : "Black";
}

std::string NameOf(PieceType type) {
  switch (type) {
    case PieceType::kPawn:
      return "pawn";
    case PieceType::kKnight:
      return "knight";
    case PieceType::kBishop:
      return "bishop";
    case PieceType::kRook:
      return "rook";
    case PieceType::kQueen:
      return "queen";
    case PieceType::kKing:
      return "king";
  }
  return "";
}

}  // namespace chess2d
