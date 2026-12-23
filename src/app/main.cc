#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>
#include <string_view>

#include "app/error_message.h"
#include "app/window.h"
#include "core/game.h"
#include "render/board_layout.h"
#include "render/board_view.h"

namespace {

constexpr chess2d::Size kInitialWindowSize = {1000, 750};

void Draw(const chess2d::Window& window, const chess2d::Game& game,
          chess2d::BoardView& view) {
  const chess2d::Size size = window.FramebufferSize();
  const chess2d::BoardLayout layout(size, chess2d::Color::kWhite);
  view.Draw(game.position(), layout, size);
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

  std::string error;
  const std::unique_ptr<chess2d::BoardView> view =
      chess2d::BoardView::Create(error);
  if (view == nullptr) {
    chess2d::ShowErrorMessage("Could not prepare the drawing.\n\nDetails: " +
                              error);
    return EXIT_FAILURE;
  }

  const chess2d::Game game;
  while (!window->ShouldClose()) {
    Draw(*window, game, *view);
    window->SwapBuffers();
    window->WaitForEvents();
  }
  return EXIT_SUCCESS;
}
