#include "app/frame_rate.h"

#include <cmath>

namespace chess2d {
namespace {

// Averaging over more frames gives a steadier number that reacts more slowly.
constexpr std::size_t kFramesToAverage = 30;

}  // namespace

void FrameRate::AddFrame(bool is_moving) {
  if (!is_moving) {
    frames_.clear();
    return;
  }
  frames_.push_back(std::chrono::steady_clock::now());
  if (frames_.size() > kFramesToAverage) frames_.pop_front();

  const std::chrono::duration<double> elapsed =
      frames_.back() - frames_.front();
  if (elapsed.count() <= 0) return;
  // Five frames have only four gaps between them.
  const auto gaps = static_cast<double>(frames_.size() - 1);
  fps_ = static_cast<int>(std::lround(gaps / elapsed.count()));
}

}  // namespace chess2d
