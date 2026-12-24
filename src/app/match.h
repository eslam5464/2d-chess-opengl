#ifndef CHESS2D_APP_MATCH_H_
#define CHESS2D_APP_MATCH_H_

#include <functional>
#include <optional>
#include <vector>

#include "ai/computer_player.h"
#include "app/game_setup.h"
#include "core/game.h"
#include "core/move.h"

namespace chess2d {

// Who the game is waiting for. Nobody before it starts and once it is over.
enum class Turn { kHuman, kComputer, kNobody };

// A game together with who plays it. It knows whose turn it is, when the
// computer thinks, and how much an undo takes back. It uses no window code.
class Match {
 public:
  // Shows the first position, but nobody can move before Start(). Calls
  // `on_move_ready` from another thread each time the computer has found a
  // move.
  explicit Match(std::function<void()> on_move_ready);

  // Gives up the current game, if there is one, and starts a new one.
  void Start(const GameSetup& setup);

  const Game& game() const { return game_; }
  // Who plays. Empty until the first game starts.
  const std::optional<GameSetup>& setup() const { return setup_; }

  // Plays a move for the side to move, whoever that is. Returns false and
  // changes nothing if it is illegal, or if the game has not started or is
  // over.
  bool Play(const Move& move);

  // Takes back the player's last move, and the computer's answer to it.
  // Returns what was taken back, the newest move first.
  std::vector<PlayedMove> Undo();
  bool CanUndo() const;

  Turn WhoseTurn() const;

  // Returns the computer's move once it has found one, without playing it. Call
  // this again and again; the first call makes it start thinking. Returns
  // nothing when it is not the computer's turn.
  std::optional<Move> AskComputer();

 private:
  Game game_;
  std::optional<GameSetup> setup_;
  ComputerPlayer computer_;
};

}  // namespace chess2d

#endif  // CHESS2D_APP_MATCH_H_
