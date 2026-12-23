#include "app/human_player.h"

#include <algorithm>
#include <vector>

#include "core/move_generation.h"

namespace chess2d {

std::optional<Move> HumanPlayer::ClickSquare(const Position& position,
                                             std::optional<Square> square) {
  const std::optional<Square> from = selected_;
  Reset();
  if (!square) return std::nullopt;

  if (from) {
    const std::vector<Move> moves = LegalMoves(position);
    const auto move =
        std::find_if(moves.begin(), moves.end(), [&](const Move& candidate) {
          return candidate.from == *from && candidate.to == *square;
        });
    if (move != moves.end()) {
      if (!move->promotion) return *move;
      selected_ = from;
      promotion_square_ = square;
      return std::nullopt;
    }
  }

  // Not a move, so the click selects a piece. A second click on the same piece
  // only cancels the selection.
  const std::optional<Piece> piece = position.PieceAt(*square);
  const bool is_own = piece && piece->color == position.side_to_move();
  if (is_own && square != from) selected_ = square;
  return std::nullopt;
}

std::optional<Move> HumanPlayer::ChoosePromotion(PieceType piece) {
  if (!selected_ || !promotion_square_) return std::nullopt;
  const Move move = {*selected_, *promotion_square_, piece};
  Reset();
  return move;
}

void HumanPlayer::Reset() {
  selected_.reset();
  promotion_square_.reset();
}

}  // namespace chess2d
