#include "app/frame_limiter.h"

#include <thread>

#ifdef _WIN32
#include <windows.h>
#endif

namespace chess2d {
namespace {

using Clock = std::chrono::steady_clock;

// Returns the shortest time between two frames.
Clock::duration FrameTime(FpsLimit limit) {
  switch (limit) {
    case FpsLimit::kMatchScreen:  // Window::SwapBuffers() waits for the screen.
    case FpsLimit::kUnlimited:
      return Clock::duration::zero();
    case FpsLimit::k60:
      return std::chrono::duration_cast<Clock::duration>(
          std::chrono::duration<double>(1.0 / 60));
    case FpsLimit::k30:
      return std::chrono::duration_cast<Clock::duration>(
          std::chrono::duration<double>(1.0 / 30));
  }
  return Clock::duration::zero();
}

}  // namespace

// Windows normally wakes a sleeping program only about 64 times a second, which
// is too coarse for 60 frames. This asks for steps of one millisecond.
FrameLimiter::FrameLimiter() {
#ifdef _WIN32
  timeBeginPeriod(1);
#endif
}

FrameLimiter::~FrameLimiter() {
#ifdef _WIN32
  timeEndPeriod(1);
#endif
}

void FrameLimiter::Wait(FpsLimit limit) {
  std::this_thread::sleep_until(next_frame_);

  // Counting from the planned time evens out small delays. After a pause it
  // counts from now, instead of hurrying to catch up.
  const Clock::duration frame_time = FrameTime(limit);
  const Clock::time_point now = Clock::now();
  const bool was_paused = now - next_frame_ > frame_time;
  next_frame_ = (was_paused ? now : next_frame_) + frame_time;
}

}  // namespace chess2d
