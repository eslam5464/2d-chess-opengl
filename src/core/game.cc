#include "core/game.h"

#include <algorithm>

#include "core/draw_rules.h"
#include "core/move_generation.h"
#include "core/notation.h"

namespace chess2d {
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
