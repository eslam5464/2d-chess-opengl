#ifndef CHESS2D_APP_SIDE_PANEL_H_
#define CHESS2D_APP_SIDE_PANEL_H_

#include <cstddef>
#include <optional>

#include "app/frame_rate.h"
#include "app/game_setup.h"
#include "app/settings.h"
#include "core/game.h"
#include "render/geometry.h"

namespace chess2d {

// What the panel shows. It only looks at these.
struct PanelContent {
  const Game& game;
  const GameSetup& setup;
  const FrameRate& frame_rate;
  bool can_undo;
};

// What the player asked for by pressing a button.
enum class PanelAction { kNone, kNewGame, kUndo, kFlipBoard };

// The strip beside the board: whose turn it is, and below that the game
// (buttons, captured pieces and the moves so far), the questions before a new
// game, or the settings. It only reads the game and reports button presses; the
// caller acts on them.
class SidePanel {
 public:
  // Draws the panel and returns the button that was just pressed. Writes what
  // the player chooses into `settings`. Call it between Gui::BeginFrame() and
  // Gui::Render(). Sizes are in window units.
  PanelAction Draw(const PanelContent& content, Settings& settings,
                   Point top_left, Size size);

  // Returns who plays in the game that PanelAction::kNewGame asks for.
  const GameSetup& next_setup() const { return next_setup_; }

  // Returns the move in the list that the mouse rested on during Draw().
  const std::optional<Move>& hovered_move() const { return hovered_move_; }

 private:
  // Each view takes the place of the others, so that the board stays visible.
  enum class View { kGame, kNewGame, kSettings };

  PanelAction DrawGameView(const PanelContent& content,
                           const Settings& settings);
  PanelAction DrawNewGame();
  // Fills the rest of the panel, except for `room_below`.
  void DrawMoves(const Game& game, float room_below);

  View view_ = View::kGame;
  GameSetup next_setup_;
  std::optional<Move> hovered_move_;

  // How many moves the list had last time. When it grows, scroll to the end.
  std::size_t moves_drawn_ = 0;
};

}  // namespace chess2d

#endif  // CHESS2D_APP_SIDE_PANEL_H_
