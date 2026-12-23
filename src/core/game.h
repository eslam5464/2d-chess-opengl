#ifndef CHESS2D_CORE_GAME_H_
#define CHESS2D_CORE_GAME_H_

#include <optional>
#include <string>
#include <vector>

#include "core/move.h"
#include "core/move_description.h"
#include "core/piece.h"
#include "core/position.h"

namespace chess2d {

enum class Outcome {
  kOngoing,
  kCheckmate,
  kStalemate,
  kFiftyMoveRule,
  kThreefoldRepetition,
  kInsufficientMaterial,
};

// A move together with everything needed to describe it later.
struct PlayedMove {
  Move move;
  // The piece that moved. A promoted pawn is still a pawn here.
  Piece piece;
  std::optional<Piece> captured;
  // The move in chess notation, such as "Nf3".
  std::string notation;
  MoveDescription description;
};

// One game of chess from its first position to its end. It accepts only legal
// moves, so a Game can never hold an impossible position.
//
//   Game game;
//   game.Play({*Square::FromName("e2"), *Square::FromName("e4"), {}});
//   if (game.GetOutcome() == Outcome::kCheckmate) { ... }
class Game {
 public:
  // Starts from the normal setup, or from any other position.
  explicit Game(const Position& start = Position::Start());

  const Position& position() const { return positions_.back(); }

  // Returns every position so far, oldest first. The last is the current one.
  const std::vector<Position>& positions() const { return positions_; }

  // Returns every move so far, oldest first.
  const std::vector<PlayedMove>& history() const { return history_; }

  // Plays a move for the side to move. Returns false and changes nothing if the
  // move is illegal or the game is over.
  bool Play(const Move& move);

  // Takes back the last move. Returns false if there is none.
  bool Undo();

  // Reports whether the game is over, and why. Draws by repetition and by the
  // fifty-move rule count immediately, without a player claiming them.
  Outcome GetOutcome() const;

  // Returns the side that gave checkmate, or nothing if nobody has won.
  std::optional<Color> Winner() const;

 private:
  bool IsThreefoldRepetition() const;

  // Every position so far, oldest first. Never empty.
  std::vector<Position> positions_;
  std::vector<PlayedMove> history_;
};

}  // namespace chess2d

#endif  // CHESS2D_CORE_GAME_H_
