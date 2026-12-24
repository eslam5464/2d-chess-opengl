#ifndef CHESS2D_APP_SIDE_PANEL_H_
#define CHESS2D_APP_SIDE_PANEL_H_

#include <optional>

#include "app/frame_rate.h"
#include "app/game_setup.h"
#include "app/match.h"
#include "app/move_list.h"
#include "app/settings.h"
#include "core/move.h"
#include "render/geometry.h"

namespace chess2d {

// What the player did in the panel during one frame.
struct PanelResult {
  // Who plays, if a new game should start.
  std::optional<GameSetup> new_game;
  bool undo = false;
  bool flip_board = false;
  // The move in the list that the mouse rests on.
  std::optional<Move> hovered_move;
};

// The strip beside the board: whose turn it is, and below that the game
// (buttons, captured pieces and the moves so far), the questions before a new
// game, or the settings. It only reads the game; the caller acts on the result.
class SidePanel {
 public:
  // Draws the panel. Writes what the player chooses into `settings` at once.
  // Call it between Gui::BeginFrame() and Gui::Render(). Sizes are in window
  // units.
  PanelResult Draw(const Match& match, const FrameRate& frame_rate,
                   Settings& settings, Point top_left, Size size);

 private:
  // Each view takes the place of the others, so that the board stays visible.
  enum class View { kGame, kNewGame, kSettings };

  PanelResult DrawGameView(const Match& match, const Settings& settings);

  // What the player opened. Before the first game it is not used, because
  // choosing an opponent is the only thing to do.
  View view_ = View::kGame;
  // The answers in the new game view, kept while the player chooses.
  GameSetup next_setup_;
  MoveList move_list_;
};

}  // namespace chess2d

#endif  // CHESS2D_APP_SIDE_PANEL_H_
