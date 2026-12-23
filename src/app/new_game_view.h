#ifndef CHESS2D_APP_NEW_GAME_VIEW_H_
#define CHESS2D_APP_NEW_GAME_VIEW_H_

#include "app/game_setup.h"

namespace chess2d {

// Draws the questions before a new game into the current panel: who plays, on
// which side and how well. Writes the answers into `setup`. Returns true
// when the player presses "Start game".
bool DrawNewGameView(GameSetup& setup);

}  // namespace chess2d

#endif  // CHESS2D_APP_NEW_GAME_VIEW_H_
