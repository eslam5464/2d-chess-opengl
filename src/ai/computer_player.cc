#include "ai/computer_player.h"

#include <chrono>
#include <utility>

#include "ai/best_move.h"

namespace chess2d {

ComputerPlayer::ComputerPlayer(std::function<void()> on_move_ready)
    : on_move_ready_(std::move(on_move_ready)) {}

void ComputerPlayer::StartThinking(const Game& game, Level level) {
  Stop();
  std::promise<std::optional<Move>> answer;
  move_ = answer.get_future();
  thread_ = std::jthread(
      [this, game, limits = LimitsFor(level, random_()),
       answer = std::move(answer)](const std::stop_token& stop) mutable {
        answer.set_value(BestMove(game, limits, stop));
        on_move_ready_();
      });
}

std::optional<Move> ComputerPlayer::TakeMove() {
  // Waiting for no time at all only asks whether the answer is there.
  const bool is_ready =
      move_.valid() &&
      move_.wait_for(std::chrono::seconds(0)) == std::future_status::ready;
  return is_ready ? move_.get() : std::nullopt;
}

void ComputerPlayer::Stop() {
  // Replacing the thread asks the old one to stop and waits for its end. After
  // that, no late answer to an old question can arrive.
  thread_ = std::jthread();
  move_ = {};
}

}  // namespace chess2d
