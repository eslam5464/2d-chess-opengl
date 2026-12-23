#include "ai/evaluation.h"

#include <algorithm>

namespace chess2d {
namespace {

// Points for each step towards the centre.
constexpr int kKnightCentre = 8;
constexpr int kBishopCentre = 5;
constexpr int kQueenCentre = 2;
constexpr int kKingCentre = 10;

constexpr int kPawnStep = 5;
constexpr int kCentralPawn = 8;
constexpr int kRookOnSeventh = 20;
constexpr int kKingLeavesHome = 20;
constexpr int kKingInCorner = 15;

// With fewer pieces than about a rook and a bishop on each side, a king is
// safe in the middle and useful there.
constexpr int kEndgamePieces = 1700;

// Returns 0 in a corner and 6 on the four squares in the middle.
int Centrality(Square square) {
  const int last = kBoardSize - 1;
  return std::min(square.file(), last - square.file()) +
         std::min(square.rank(), last - square.rank());
}

int KingScore(Square square, int home_distance, bool is_endgame) {
  if (is_endgame) return kKingCentre * Centrality(square);
  const bool is_in_corner = square.file() <= 2 || square.file() >= 6;
  return (is_in_corner ? kKingInCorner : 0) - kKingLeavesHome * home_distance;
}

// Returns how well a piece stands. Rules of thumb that every chess book gives.
int PlaceScore(Piece piece, Square square, bool is_endgame) {
  const int home_distance = piece.color == Color::kWhite
                                ? square.rank()
                                : kBoardSize - 1 - square.rank();
  switch (piece.type) {
    case PieceType::kPawn: {
      const bool is_central = square.file() == 3 || square.file() == 4;
      return home_distance * (kPawnStep + (is_central ? kCentralPawn : 0));
    }
    case PieceType::kKnight:
      return kKnightCentre * Centrality(square);
    case PieceType::kBishop:
      return kBishopCentre * Centrality(square);
    case PieceType::kRook:
      return home_distance == kBoardSize - 2 ? kRookOnSeventh : 0;
    case PieceType::kQueen:
      return kQueenCentre * Centrality(square);
    case PieceType::kKing:
      return KingScore(square, home_distance, is_endgame);
  }
  return 0;
}

// Calls `visit` with every piece and its square.
template <typename Visitor>
void ForEachPiece(const Position& position, Visitor visit) {
  for (int rank = 0; rank < kBoardSize; ++rank) {
    for (int file = 0; file < kBoardSize; ++file) {
      const Square square = *Square::At(file, rank);
      if (const std::optional<Piece> piece = position.PieceAt(square)) {
        visit(*piece, square);
      }
    }
  }
}

}  // namespace

int SearchValue(PieceType type) {
  switch (type) {
    case PieceType::kPawn:
      return 100;
    case PieceType::kKnight:
      return 320;
    case PieceType::kBishop:
      return 330;
    case PieceType::kRook:
      return 500;
    case PieceType::kQueen:
      return 900;
    case PieceType::kKing:
      return 0;
  }
  return 0;
}

int Evaluate(const Position& position) {
  int pieces = 0;
  ForEachPiece(position, [&](Piece piece, Square) {
    if (piece.type != PieceType::kPawn) pieces += SearchValue(piece.type);
  });
  const bool is_endgame = pieces <= kEndgamePieces;

  int score = 0;
  ForEachPiece(position, [&](Piece piece, Square square) {
    const int value =
        SearchValue(piece.type) + PlaceScore(piece, square, is_endgame);
    score += piece.color == position.side_to_move() ? value : -value;
  });
  return score;
}

}  // namespace chess2d
