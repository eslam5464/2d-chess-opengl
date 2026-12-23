#ifndef CHESS2D_APP_SIDE_PANEL_H_
#define CHESS2D_APP_SIDE_PANEL_H_

#include <cstddef>
#include <optional>

#include "core/game.h"
#include "render/geometry.h"

namespace chess2d {

// What the player asked for by pressing a button.
enum class PanelAction { kNone, kNewGame, kUndo, kFlipBoard };

// The strip beside the board: whose turn it is, buttons, and the moves so far.
// It only reads the game and reports button presses; the caller acts on them.
class SidePanel {
 public:
  // Draws the panel and returns the button that was just pressed. Call it
  // between Gui::BeginFrame() and Gui::Render(). Sizes are in window units.
  PanelAction Draw(const Game& game, Point top_left, Size size);

 private:
  void DrawMoves(const Game& game);

  // How many moves the list had last time. When it grows, scroll to the end.
  std::size_t moves_drawn_ = 0;
};

// Asks what a pawn should become, in a small window around `center`. Returns
// the choice once the player has made one.
std::optional<PieceType> DrawPromotionPicker(Point center);

}  // namespace chess2d

#endif  // CHESS2D_APP_SIDE_PANEL_H_
