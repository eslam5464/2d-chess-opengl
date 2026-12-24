#include "app/match.h"

#include <utility>

namespace chess2d {

Match::Match(std::function<void()> on_move_ready)
    : computer_(std::move(on_move_ready)) {}

void Match::Start(const GameSetup& setup) {
  computer_.Stop();
  game_ = Game();
  setup_ = setup;
}

bool Match::Play(const Move& move) {
  return WhoseTurn() != Turn::kNobody && game_.Play(move);
}

std::vector<PlayedMove> Match::Undo() {
  std::vector<PlayedMove> undone;
  if (!CanUndo()) return undone;

  computer_.Stop();
  // Stopping at the computer's turn would only make it move again.
  do {
    undone.push_back(game_.history().back());
    game_.Undo();
  } while (WhoseTurn() == Turn::kComputer);
  return undone;
}

bool Match::CanUndo() const {
  if (!setup_) return false;
  // The computer's first move is not the player's to take back.
  const std::size_t first = setup_->computer == Color::kWhite ? 1 : 0;
  return game_.history().size() > first;
}

Turn Match::WhoseTurn() const {
  if (!setup_ || game_.GetOutcome() != Outcome::kOngoing) {
    return Turn::kNobody;
  }
  return setup_->computer == game_.position().side_to_move() ? Turn::kComputer
                                                             : Turn::kHuman;
}

std::optional<Move> Match::AskComputer() {
  if (WhoseTurn() != Turn::kComputer) return std::nullopt;
  if (!computer_.is_thinking()) computer_.StartThinking(game_, setup_->level);
  return computer_.TakeMove();
}

}  // namespace chess2d
