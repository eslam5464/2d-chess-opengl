#include "core/game.h"

#include <algorithm>

#include "core/move_generation.h"
#include "core/notation.h"

namespace chess2d {
namespace {

// Fifty moves by each side.
constexpr int kFiftyMoveRuleHalfmoves = 100;

// Reports whether the side to move can really capture en passant now.
bool CanCaptureEnPassant(const Position& position) {
  if (!position.en_passant_target()) return false;

  const Piece pawn{PieceType::kPawn, position.side_to_move()};
  const std::vector<Move> moves = LegalMoves(position);
  return std::any_of(moves.begin(), moves.end(), [&](const Move& move) {
    return move.to == position.en_passant_target() &&
           position.PieceAt(move.from) == pawn;
  });
}

// Compares positions the way the repetition rule does: the same pieces, the
// same side to move, and the same possible moves. Move counters do not matter.
bool IsSameForRepetition(const Position& a, const Position& b) {
  return a.board() == b.board() && a.side_to_move() == b.side_to_move() &&
         a.castling_rights() == b.castling_rights() &&
         CanCaptureEnPassant(a) == CanCaptureEnPassant(b);
}

// Reports whether no series of moves could lead to checkmate: only kings, one
// extra knight or bishop, or any bishops that all stand on the same colour.
bool HasInsufficientMaterial(const Position& position) {
  int knights = 0;
  int light_bishops = 0;
  int dark_bishops = 0;
  for (int rank = 0; rank < kBoardSize; ++rank) {
    for (int file = 0; file < kBoardSize; ++file) {
      const Square square = *Square::At(file, rank);
      const std::optional<Piece> piece = position.PieceAt(square);
      if (!piece || piece->type == PieceType::kKing) continue;

      if (piece->type == PieceType::kKnight) {
        ++knights;
      } else if (piece->type == PieceType::kBishop) {
        ++(square.is_dark() ? dark_bishops : light_bishops);
      } else {
        return false;
      }
    }
  }
  if (knights > 0) return knights + light_bishops + dark_bishops == 1;
  return light_bishops == 0 || dark_bishops == 0;
}

}  // namespace

Game::Game(const Position& start) : positions_({start}) {}

bool Game::Play(const Move& move) {
  if (GetOutcome() != Outcome::kOngoing) return false;

  const std::vector<Move> legal = LegalMoves(position());
  if (std::find(legal.begin(), legal.end(), move) == legal.end()) return false;

  std::optional<Piece> captured;
  if (const std::optional<Square> square = position().CaptureSquare(move)) {
    captured = position().PieceAt(*square);
  }
  history_.push_back({move, *position().PieceAt(move.from), captured,
                      Notation(position(), move),
                      DescribeMove(position(), move)});
  positions_.push_back(position().After(move));
  return true;
}

bool Game::Undo() {
  if (positions_.size() == 1) return false;
  positions_.pop_back();
  history_.pop_back();
  return true;
}

Outcome Game::GetOutcome() const {
  // Checkmate comes first: it wins even on the last of the fifty moves.
  if (LegalMoves(position()).empty()) {
    return IsInCheck(position(), position().side_to_move())
               ? Outcome::kCheckmate
               : Outcome::kStalemate;
  }
  if (HasInsufficientMaterial(position())) {
    return Outcome::kInsufficientMaterial;
  }
  if (position().halfmove_clock() >= kFiftyMoveRuleHalfmoves) {
    return Outcome::kFiftyMoveRule;
  }
  if (IsThreefoldRepetition()) return Outcome::kThreefoldRepetition;
  return Outcome::kOngoing;
}

std::optional<Color> Game::Winner() const {
  if (GetOutcome() != Outcome::kCheckmate) return std::nullopt;
  return Opponent(position().side_to_move());
}

bool Game::IsThreefoldRepetition() const {
  const auto same = [this](const Position& earlier) {
    return IsSameForRepetition(earlier, position());
  };
  return std::count_if(positions_.begin(), positions_.end(), same) >= 3;
}

}  // namespace chess2d
