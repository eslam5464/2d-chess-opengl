#ifndef CHESS2D_AI_COMPUTER_PLAYER_H_
#define CHESS2D_AI_COMPUTER_PLAYER_H_

#include <functional>
#include <future>
#include <optional>
#include <random>
#include <thread>

#include "ai/level.h"
#include "core/game.h"
#include "core/move.h"

namespace chess2d {

// Thinks about a move on a second thread, so that the window keeps reacting.
// It works on its own copy of the game and never changes the real one.
//
//   player.StartThinking(game, Level::kEasy);
//   // Later, as often as you like:
//   if (const std::optional<Move> move = player.TakeMove()) game.Play(*move);
//
// Call all functions from the same thread.
class ComputerPlayer {
 public:
  // Calls `on_move_ready` each time a move is ready. The call comes from the
  // second thread, so it may only do what is safe there.
  explicit ComputerPlayer(std::function<void()> on_move_ready);

  // Starts looking for a move, and gives up any earlier search.
  void StartThinking(const Game& game, Level level);

  // Returns the move once it is ready, and only once. Never waits.
  std::optional<Move> TakeMove();

  // Gives up. Call this when the game changes in any other way than by the
  // move returned here.
  void Stop();

  // Reports whether a move was asked for and not taken yet.
  bool is_thinking() const { return move_.valid(); }

 private:
  const std::function<void()> on_move_ready_;
  std::random_device random_;
  // Receives the move from the second thread. Valid from the question until the
  // answer is taken.
  std::future<std::optional<Move>> move_;

  // Must be last. Destroying it stops the search and waits for its end, and
  // until then the search uses the members above.
  std::jthread thread_;
};

}  // namespace chess2d

#endif  // CHESS2D_AI_COMPUTER_PLAYER_H_
