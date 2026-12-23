#ifndef CHESS2D_APP_SIDE_PANEL_H_
#define CHESS2D_APP_SIDE_PANEL_H_

#include <cstddef>
#include <optional>

#include "app/frame_rate.h"
#include "app/settings.h"
#include "core/game.h"
#include "render/geometry.h"

namespace chess2d {

// What the player asked for by pressing a button.
enum class PanelAction { kNone, kNewGame, kUndo, kFlipBoard };

// The strip beside the board: whose turn it is, and below that either the game
// (buttons, captured pieces and the moves so far) or the settings. It only
// reads the game and reports button presses; the caller acts on them.
class SidePanel {
 public:
  // Draws the panel and returns the button that was just pressed. Writes what
  // the player chooses into `settings`. Call it between Gui::BeginFrame() and
  // Gui::Render(). Sizes are in window units.
  PanelAction Draw(const Game& game, const FrameRate& frame_rate,
                   Settings& settings, Point top_left, Size size);

  // Returns the move in the list that the mouse rested on during Draw().
  const std::optional<Move>& hovered_move() const { return hovered_move_; }

 private:
  // The settings take the place of the game, so that the board stays visible.
  enum class View { kGame, kSettings };

  PanelAction DrawGameView(const Game& game, const Settings& settings);
  // Fills the rest of the panel, except for `room_below`.
  void DrawMoves(const Game& game, float room_below);

  View view_ = View::kGame;
  std::optional<Move> hovered_move_;

  // How many moves the list had last time. When it grows, scroll to the end.
  std::size_t moves_drawn_ = 0;
};

}  // namespace chess2d

#endif  // CHESS2D_APP_SIDE_PANEL_H_
