#include "ai/computer_player.h"

#include <utility>

#include "ai/best_move.h"

namespace chess2d {

ComputerPlayer::ComputerPlayer(std::function<void()> on_move_ready)
    : on_move_ready_(std::move(on_move_ready)) {}

void ComputerPlayer::StartThinking(const Game& game, Level level) {
  Stop();
  is_thinking_ = true;
  const SearchLimits limits = LimitsFor(level, random_());
  thread_ = std::jthread([this, game, limits](const std::stop_token& stop) {
    const std::optional<Move> move = BestMove(game, limits, stop);
    {
      const std::scoped_lock lock(mutex_);
      move_ = move;
    }
    on_move_ready_();
  });
}

std::optional<Move> ComputerPlayer::TakeMove() {
  const std::scoped_lock lock(mutex_);
  if (!move_) return std::nullopt;
  is_thinking_ = false;
  return std::exchange(move_, std::nullopt);
}

void ComputerPlayer::Stop() {
  // Replacing the thread asks the old one to stop and waits for its end. After
  // that, no late answer to an old question can arrive.
  thread_ = std::jthread();
  is_thinking_ = false;
  move_.reset();
}

}  // namespace chess2d
