#include <glad/gl.h>

#include <cstdlib>
#include <iostream>
#include <memory>
#include <string_view>

#include "app/window.h"

namespace {

constexpr chess2d::Size kInitialWindowSize = {1000, 750};

void Draw(const chess2d::Window& window) {
  const chess2d::Size size = window.FramebufferSize();
  glViewport(0, 0, size.width, size.height);
  glClearColor(0.13F, 0.16F, 0.20F, 1.0F);
  glClear(GL_COLOR_BUFFER_BIT);
}

}  // namespace

int main(int argc, char* argv[]) {
  if (argc > 1 && std::string_view(argv[1]) == "--version") {
    std::cout << "chess2d " << CHESS2D_VERSION << '\n';
    return EXIT_SUCCESS;
  }

  const std::unique_ptr<chess2d::Window> window =
      chess2d::Window::Open("2D Chess", kInitialWindowSize);
  if (window == nullptr) return EXIT_FAILURE;

  while (!window->ShouldClose()) {
    Draw(*window);
    window->SwapBuffers();
    window->WaitForEvents();
  }
  return EXIT_SUCCESS;
}
