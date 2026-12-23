#ifndef CHESS2D_APP_FRAME_LIMITER_H_
#define CHESS2D_APP_FRAME_LIMITER_H_

#include <chrono>

#include "app/settings.h"

namespace chess2d {

// Slows the main loop down to the number of frames per second (FPS) that the
// player chose. Drawing less often saves power.
class FrameLimiter {
 public:
  FrameLimiter();
  ~FrameLimiter();
  FrameLimiter(const FrameLimiter&) = delete;
  FrameLimiter& operator=(const FrameLimiter&) = delete;

  // Sleeps until the next frame may start. Call it once for each frame.
  void Wait(FpsLimit limit);

 private:
  std::chrono::steady_clock::time_point next_frame_;
};

}  // namespace chess2d

#endif  // CHESS2D_APP_FRAME_LIMITER_H_
