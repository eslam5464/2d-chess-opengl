#include "app/human_player.h"

#include <algorithm>
#include <vector>

#include "core/move_generation.h"

namespace chess2d {

std::optional<Move> HumanPlayer::Press(const Position& position,
                                       std::optional<Square> square) {
  const std::optional<Square> previous = selected_;
  Reset();
  if (!square) return std::nullopt;

  std::optional<Move> move;
  if (previous && TryMove(position, *previous, *square, move)) return move;

  const std::optional<Piece> piece = position.PieceAt(*square);
  if (piece && piece->color == position.side_to_move()) {
    selected_ = square;
    is_holding_ = true;
    cancels_on_release_ = square == previous;
  }
  return std::nullopt;
}

std::optional<Move> HumanPlayer::Release(const Position& position,
                                         std::optional<Square> square) {
  if (!is_holding_) return std::nullopt;
  is_holding_ = false;
  if (!square) return std::nullopt;
  if (square == selected_) {
    if (cancels_on_release_) Reset();
    return std::nullopt;
  }

  std::optional<Move> move;
  TryMove(position, *selected_, *square, move);
  return move;
}

bool HumanPlayer::TryMove(const Position& position, Square from, Square to,
                          std::optional<Move>& move) {
  const std::vector<Move> moves = LegalMovesFrom(position, from);
  const auto found =
      std::find_if(moves.begin(), moves.end(),
                   [to](const Move& candidate) { return candidate.to == to; });
  if (found == moves.end()) return false;

  Reset();
  if (found->promotion) {
    selected_ = from;
    promotion_square_ = to;
  } else {
    move = *found;
  }
  return true;
}

std::optional<Move> HumanPlayer::ChoosePromotion(PieceType piece) {
  if (!selected_ || !promotion_square_) return std::nullopt;
  const Move move = {*selected_, *promotion_square_, piece};
  Reset();
  return move;
}

void HumanPlayer::Reset() {
  selected_.reset();
  is_holding_ = false;
  cancels_on_release_ = false;
  promotion_square_.reset();
}

}  // namespace chess2d
