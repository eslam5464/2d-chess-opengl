#include "app/window.h"

// glad must come before GLFW: it replaces the system's OpenGL header.
// clang-format off
#include <glad/gl.h>
#include <GLFW/glfw3.h>
// clang-format on

#include <algorithm>

#include "app/error_message.h"

namespace chess2d {
namespace {

// Returns the reason for the most recent GLFW failure.
std::string LastGlfwError() {
  const char* description = nullptr;
  glfwGetError(&description);
  return description != nullptr ? description : "unknown reason";
}

// Measure each pixel at four places and mix the results, which smooths slanted
// edges. This is called multisampling.
constexpr int kSamplesPerPixel = 4;

// Returns the largest content size that still leaves the title bar and the
// taskbar visible, or `size` if that is smaller.
Size FitToScreen(GLFWwindow* window, Size size) {
  GLFWmonitor* monitor = glfwGetPrimaryMonitor();
  if (monitor == nullptr) return size;

  Size screen;
  glfwGetMonitorWorkarea(monitor, nullptr, nullptr, &screen.width,
                         &screen.height);
  int left = 0;
  int top = 0;
  int right = 0;
  int bottom = 0;
  glfwGetWindowFrameSize(window, &left, &top, &right, &bottom);
  return {std::min(size.width, screen.width - left - right),
          std::min(size.height, screen.height - top - bottom)};
}

GLFWwindow* CreateOpenGl33Window(const std::string& title, Size size) {
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  glfwWindowHint(GLFW_SAMPLES, kSamplesPerPixel);
  // Open a larger window if the user has enlarged everything on the screen.
  glfwWindowHint(GLFW_SCALE_TO_MONITOR, GLFW_TRUE);
  return glfwCreateWindow(size.width, size.height, title.c_str(), nullptr,
                          nullptr);
}

}  // namespace

std::unique_ptr<Window> Window::Open(const std::string& title, Size size) {
  if (glfwInit() == GLFW_FALSE) {
    ShowErrorMessage("Could not access the screen: " + LastGlfwError());
    return nullptr;
  }

  GLFWwindow* handle = CreateOpenGl33Window(title, size);
  if (handle == nullptr) {
    ShowErrorMessage(
        "Could not open a window. The game needs OpenGL 3.3; updating the "
        "graphics driver may help.\n\nDetails: " +
        LastGlfwError());
    glfwTerminate();
    return nullptr;
  }

  // From here on the Window object is responsible for cleaning up.
  std::unique_ptr<Window> window(new Window(handle));
  // Display scaling can make the window larger than we asked for.
  const Size fitting = FitToScreen(handle, window->WindowSize());
  glfwSetWindowSize(handle, fitting.width, fitting.height);
  glfwMakeContextCurrent(handle);
  if (gladLoadGL(glfwGetProcAddress) == 0) {
    ShowErrorMessage("Could not load the OpenGL functions.");
    return nullptr;
  }
  window->SetVsync(true);
  return window;
}

Window::Window(GLFWwindow* handle) : handle_(handle) {}

Window::~Window() {
  glfwDestroyWindow(handle_);
  glfwTerminate();
}

void Window::SetMinimumSize(Size size) {
  const Size fitting = FitToScreen(handle_, size);
  glfwSetWindowSizeLimits(handle_, fitting.width, fitting.height,
                          GLFW_DONT_CARE, GLFW_DONT_CARE);
}

bool Window::ShouldClose() const {
  return glfwWindowShouldClose(handle_) == GLFW_TRUE;
}

void Window::SwapBuffers() { glfwSwapBuffers(handle_); }

void Window::SetVsync(bool enabled) { glfwSwapInterval(enabled ? 1 : 0); }

void Window::PollEvents() { glfwPollEvents(); }

void Window::WaitForEvents() { glfwWaitEvents(); }

void Window::WakeUp() { glfwPostEmptyEvent(); }

Size Window::FramebufferSize() const {
  Size size;
  glfwGetFramebufferSize(handle_, &size.width, &size.height);
  return size;
}

Size Window::WindowSize() const {
  Size size;
  glfwGetWindowSize(handle_, &size.width, &size.height);
  return size;
}

}  // namespace chess2d
