#ifndef CHESS2D_APP_SETTINGS_H_
#define CHESS2D_APP_SETTINGS_H_

namespace chess2d {

// How often the picture may be drawn while something moves. The game draws
// nothing while it waits for the player, whatever this says.
enum class FpsLimit { kMatchScreen, kUnlimited, k60, k30 };

// What the player can choose in the side panel. Lasts until the game closes.
struct Settings {
  // The letters and numbers along the edges of the board.
  bool show_square_names = true;
  // Off: pieces jump to their square.
  bool slide_pieces = true;
  FpsLimit fps_limit = FpsLimit::kMatchScreen;
  bool show_fps = false;
};

}  // namespace chess2d

#endif  // CHESS2D_APP_SETTINGS_H_
