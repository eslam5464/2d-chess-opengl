#ifndef CHESS2D_APP_SETTINGS_VIEW_H_
#define CHESS2D_APP_SETTINGS_VIEW_H_

#include "app/settings.h"

namespace chess2d {

// Draws all settings into the current panel. Every change goes into `settings`
// at once, so the player sees the effect while choosing. Returns true when the
// player wants to go back to the game.
bool DrawSettingsView(Settings& settings);

}  // namespace chess2d

#endif  // CHESS2D_APP_SETTINGS_VIEW_H_
