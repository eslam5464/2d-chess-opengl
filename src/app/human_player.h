#ifndef CHESS2D_APP_HUMAN_PLAYER_H_
#define CHESS2D_APP_HUMAN_PLAYER_H_

#include <optional>

#include "core/move.h"
#include "core/position.h"
#include "core/square.h"

namespace chess2d {

// Turns the mouse into moves. A piece can be dragged, or clicked before
// clicking where it goes. It remembers what is selected but never changes the
// game; the caller plays the moves.
class HumanPlayer {
 public:
  // Handles the mouse button going down or up on a square, or beside the board
  // if `square` is empty. Returns a legal move once one is complete. If a pawn
  // must be promoted, it returns nothing and waits for ChoosePromotion().
  std::optional<Move> Press(const Position& position,
                            std::optional<Square> square);
  std::optional<Move> Release(const Position& position,
                              std::optional<Square> square);

  // Completes the waiting promotion. Returns nothing if none is waiting.
  std::optional<Move> ChoosePromotion(PieceType piece);

  // Forgets the selection. Call this when the position changes in any other way
  // than by the move returned here.
  void Reset();

  std::optional<Square> selected() const { return selected_; }
  // Reports whether the button went down on the selected piece and is not up
  // yet.
  bool is_holding() const { return is_holding_; }
  bool is_choosing_promotion() const { return promotion_square_.has_value(); }

 private:
  // Moves the piece on `from` if that is legal, or starts choosing a promotion.
  // Returns false and changes nothing if it cannot go there.
  bool TryMove(const Position& position, Square from, Square to,
               std::optional<Move>& move);

  std::optional<Square> selected_;
  bool is_holding_ = false;
  // The piece was already selected when the button went down, so a click
  // without dragging cancels the selection.
  bool cancels_on_release_ = false;
  // Where the selected pawn goes once the player has chosen a piece.
  std::optional<Square> promotion_square_;
};

}  // namespace chess2d

#endif  // CHESS2D_APP_HUMAN_PLAYER_H_
