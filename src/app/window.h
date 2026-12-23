#ifndef CHESS2D_APP_WINDOW_H_
#define CHESS2D_APP_WINDOW_H_

#include <memory>
#include <string>

struct GLFWwindow;

namespace chess2d {

struct Size {
  int width = 0;
  int height = 0;
};

// Owns the game window and its OpenGL 3.3 context. Destroying the object
// closes the window. Only one may exist at a time, and only the main thread may
// use it, because the operating system requires that.
//
//   std::unique_ptr<Window> window = Window::Open("Title", {800, 600});
//   while (!window->ShouldClose()) {
//     // Draw here.
//     window->SwapBuffers();
//     window->WaitForEvents();
//   }
class Window {
 public:
  // Opens a window with the given content size. Shows the user a message and
  // returns nullptr if there is no screen or no OpenGL 3.3 support.
  static std::unique_ptr<Window> Open(const std::string& title, Size size);

  ~Window();
  Window(const Window&) = delete;
  Window& operator=(const Window&) = delete;

  // Reports whether the user has asked to close the window.
  bool ShouldClose() const;

  // Puts everything drawn since the last call on the screen.
  void SwapBuffers();

  // Sleeps until something happens, such as a click or a resize. An idle game
  // therefore uses no processor time.
  void WaitForEvents();

  // Returns the drawing area in pixels. On high-density screens this is larger
  // than the window size.
  Size FramebufferSize() const;

 private:
  explicit Window(GLFWwindow* handle);

  GLFWwindow* handle_;
};

}  // namespace chess2d

#endif  // CHESS2D_APP_WINDOW_H_
