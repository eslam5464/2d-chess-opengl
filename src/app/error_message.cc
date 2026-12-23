#include "app/error_message.h"

#ifdef _WIN32
#include <windows.h>
#else
#include <iostream>
#endif

namespace chess2d {

void ShowErrorMessage(const std::string& message) {
#ifdef _WIN32
  MessageBoxA(nullptr, message.c_str(), "2D Chess", MB_OK | MB_ICONERROR);
#else
  std::cerr << "2D Chess: " << message << '\n';
#endif
}

}  // namespace chess2d
