#include <cstdlib>
#include <iostream>
#include <memory>
#include <string_view>

#include "app/app.h"

int main(int argc, char* argv[]) {
  if (argc > 1 && std::string_view(argv[1]) == "--version") {
    std::cout << "chess2d " << CHESS2D_VERSION << '\n';
    return EXIT_SUCCESS;
  }

  const std::unique_ptr<chess2d::App> app = chess2d::App::Create();
  if (app == nullptr) return EXIT_FAILURE;
  app->Run();
  return EXIT_SUCCESS;
}
