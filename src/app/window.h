#ifndef CHESS2D_APP_WINDOW_H_
#define CHESS2D_APP_WINDOW_H_

#include <memory>
#include <string>

#include "render/geometry.h"

struct GLFWwindow;

namespace chess2d {

// Owns the game window and its OpenGL 3.3 context. Destroying the object
// closes the window. Only one may exist at a time, and only the main thread may
// use it, because the operating system requires that. WakeUp() is the
// exception.
//
//   std::unique_ptr<Window> window = Window::Open("Title", {800, 600});
//   while (!window->ShouldClose()) {
//     // Draw here.
//     window->SwapBuffers();
//     window->WaitForEvents();
//   }
class Window {
 public:
  // Opens a window with the given content size, or a smaller one if that does
  // not fit on the screen. Shows the user a message and returns nullptr if
  // there is no screen or no OpenGL 3.3 support.
  static std::unique_ptr<Window> Open(const std::string& title, Size size);

  ~Window();
  Window(const Window&) = delete;
  Window& operator=(const Window&) = delete;

  // Stops the user from making the window smaller than this, in the units of
  // WindowSize(). A size that does not fit on the screen is reduced.
  void SetMinimumSize(Size size);

  // Reports whether the user has asked to close the window.
  bool ShouldClose() const;

  // Puts everything drawn since the last call on the screen.
  void SwapBuffers();

  // Chooses whether SwapBuffers() waits until the screen is ready for the next
  // picture. Waiting (VSync) prevents tearing: parts of two pictures at once.
  void SetVsync(bool enabled);

  // Reads what has happened since the last call, without waiting.
  void PollEvents();

  // Sleeps until something happens, such as a click or a resize. An idle game
  // therefore uses no processor time.
  void WaitForEvents();

  // Ends WaitForEvents() early. The only function here that any thread may
  // call.
  static void WakeUp();

  // Returns the drawing area in pixels. On high-density screens this is larger
  // than the window size.
  Size FramebufferSize() const;

  // Returns the size in the units of mouse positions.
  Size WindowSize() const;

  // Gives libraries that work with GLFW directly access to the window.
  GLFWwindow* handle() const { return handle_; }

 private:
  explicit Window(GLFWwindow* handle);

  GLFWwindow* handle_;
};

}  // namespace chess2d

#endif  // CHESS2D_APP_WINDOW_H_
