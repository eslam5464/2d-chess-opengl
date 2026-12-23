#include "app/slide.h"

#include <utility>

namespace chess2d {
namespace {

constexpr std::chrono::duration<float> kDuration{0.2F};

// Starts fast and slows down towards the end, like a hand placing a piece.
// `time` and the result run from 0 to 1.
float EaseOut(float time) {
  const float rest = 1 - time;
  return 1 - rest * rest * rest;
}

}  // namespace

void Slide::Start(std::vector<Move> moves) {
  moves_ = std::move(moves);
  start_ = std::chrono::steady_clock::now();
}

bool Slide::is_running() const {
  return !moves_.empty() &&
         std::chrono::steady_clock::now() - start_ < kDuration;
}

std::vector<LiftedPiece> Slide::Pieces(const BoardLayout& layout) const {
  if (!is_running()) return {};

  const std::chrono::duration<float> elapsed =
      std::chrono::steady_clock::now() - start_;
  const float progress = EaseOut(elapsed / kDuration);
  std::vector<LiftedPiece> pieces;
  for (const Move& move : moves_) {
    const Point from = layout.TopLeft(move.from);
    const Point to = layout.TopLeft(move.to);
    pieces.push_back({move.to,
                      {from.x + (to.x - from.x) * progress,
                       from.y + (to.y - from.y) * progress}});
  }
  return pieces;
}

}  // namespace chess2d
