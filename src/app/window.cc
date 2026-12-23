#include "app/window.h"

// glad must come before GLFW: it replaces the system's OpenGL header.
// clang-format off
#include <glad/gl.h>
#include <GLFW/glfw3.h>
// clang-format on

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

// Leaves room for the side panel and a usable board.
constexpr Size kSmallestWindow = {560, 360};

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
  glfwSetWindowSizeLimits(handle, kSmallestWindow.width, kSmallestWindow.height,
                          GLFW_DONT_CARE, GLFW_DONT_CARE);
  glfwMakeContextCurrent(handle);
  if (gladLoadGL(glfwGetProcAddress) == 0) {
    ShowErrorMessage("Could not load the OpenGL functions.");
    return nullptr;
  }
  // Wait for the screen's refresh when swapping, which prevents tearing.
  glfwSwapInterval(1);
  return window;
}

Window::Window(GLFWwindow* handle) : handle_(handle) {}

Window::~Window() {
  glfwDestroyWindow(handle_);
  glfwTerminate();
}

bool Window::ShouldClose() const {
  return glfwWindowShouldClose(handle_) == GLFW_TRUE;
}

void Window::SwapBuffers() { glfwSwapBuffers(handle_); }

void Window::WaitForEvents() { glfwWaitEvents(); }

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
