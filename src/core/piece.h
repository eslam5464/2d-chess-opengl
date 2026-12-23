#ifndef CHESS2D_CORE_PIECE_H_
#define CHESS2D_CORE_PIECE_H_

namespace chess2d {

enum class Color { kWhite, kBlack };

enum class PieceType { kPawn, kKnight, kBishop, kRook, kQueen, kKing };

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
