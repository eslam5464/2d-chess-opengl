#ifndef CHESS2D_CORE_PIECE_H_
#define CHESS2D_CORE_PIECE_H_

#include <cstdint>

namespace chess2d {

// One byte each, so that a Position is small and fast to copy.
enum class Color : std::uint8_t { kWhite, kBlack };

enum class PieceType : std::uint8_t {
  kPawn,
  kKnight,
  kBishop,
  kRook,
  kQueen,
  kKing
};

struct Piece {
  PieceType type;
  Color color;

  bool operator==(const Piece&) const = default;
};

constexpr Color Opponent(Color color) {
  return color == Color::kWhite ? Color::kBlack : Color::kWhite;
}

// Returns the direction in which this side's pawns move: +1 is up the board.
constexpr int PawnDirection(Color color) {
  return color == Color::kWhite ? 1 : -1;
}

}  // namespace chess2d

#endif  // CHESS2D_CORE_PIECE_H_
