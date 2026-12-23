#ifndef CHESS2D_APP_ERROR_MESSAGE_H_
#define CHESS2D_APP_ERROR_MESSAGE_H_

#include <string>

namespace chess2d {

// Tells the user why the game cannot continue. Opens a message box on Windows,
// where a game has no console to print to. Prints to standard error elsewhere.
void ShowErrorMessage(const std::string& message);

}  // namespace chess2d

#endif  // CHESS2D_APP_ERROR_MESSAGE_H_
