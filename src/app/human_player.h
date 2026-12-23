#ifndef CHESS2D_APP_HUMAN_PLAYER_H_
#define CHESS2D_APP_HUMAN_PLAYER_H_

#include <optional>

#include "core/move.h"
#include "core/position.h"
#include "core/square.h"

namespace chess2d {

// Turns clicks into moves: first a piece, then where it goes. It remembers what
// is selected but never changes the game; the caller plays the moves.
class HumanPlayer {
 public:
  // Handles a click on a square, or beside the board if `square` is empty.
  // Returns a legal move once the click completes one. If a pawn must be
  // promoted, it returns nothing and waits for ChoosePromotion().
  std::optional<Move> ClickSquare(const Position& position,
                                  std::optional<Square> square);

  // Completes the waiting promotion. Returns nothing if none is waiting.
  std::optional<Move> ChoosePromotion(PieceType piece);

  // Forgets the selection. Call this when the position changes in any other way
  // than by the move returned here.
  void Reset();

  std::optional<Square> selected() const { return selected_; }
  bool is_choosing_promotion() const { return promotion_square_.has_value(); }

 private:
  std::optional<Square> selected_;
  // Where the selected pawn goes once the player has chosen a piece.
  std::optional<Square> promotion_square_;
};

}  // namespace chess2d

#endif  // CHESS2D_APP_HUMAN_PLAYER_H_
