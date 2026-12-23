#ifndef CHESS2D_APP_FRAME_RATE_H_
#define CHESS2D_APP_FRAME_RATE_H_

#include <chrono>
#include <deque>

namespace chess2d {

// Measures how many frames per second are drawn while something moves.
class FrameRate {
 public:
  // Call this once for each frame.
  void AddFrame(bool is_moving);

  // Returns the speed of the current movement, or of the last one.
  int fps() const { return fps_; }
  bool is_moving() const { return !frames_.empty(); }

 private:
  // When the latest frames of this movement were drawn.
  std::deque<std::chrono::steady_clock::time_point> frames_;
  int fps_ = 0;
};

}  // namespace chess2d

#endif  // CHESS2D_APP_FRAME_RATE_H_
