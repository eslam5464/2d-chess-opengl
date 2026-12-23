#ifndef CHESS2D_APP_GAME_SETUP_H_
#define CHESS2D_APP_GAME_SETUP_H_

#include <optional>

#include "ai/level.h"
#include "core/piece.h"

namespace chess2d {

// Who plays a game. Chosen before it starts and fixed until the next one.
struct GameSetup {
  // The computer's side. Empty when two people play.
  std::optional<Color> computer = Color::kBlack;
  Level level = Level::kMedium;
};

}  // namespace chess2d

#endif  // CHESS2D_APP_GAME_SETUP_H_
