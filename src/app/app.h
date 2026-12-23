#ifndef CHESS2D_APP_APP_H_
#define CHESS2D_APP_APP_H_

#include <memory>

#include "app/gui.h"
#include "app/human_player.h"
#include "app/side_panel.h"
#include "app/window.h"
#include "core/game.h"
#include "render/board_layout.h"
#include "render/board_view.h"

namespace chess2d {

// The whole program: it connects the window, the game and the drawing, and is
// the only class that knows about all of them.
class App {
 public:
  // Opens the window. Tells the user why and returns nullptr if that fails.
  static std::unique_ptr<App> Create();

  // Runs until the user closes the window.
  void Run();

 private:
  // Sizes for the current window. Both parts are in window units.
  struct Areas {
    Size board;
    Size panel;
  };

  App(std::unique_ptr<Window> window, std::unique_ptr<BoardView> board_view,
      std::unique_ptr<Gui> gui);

  // Reacts to the mouse, then draws the result.
  void DrawFrame();

  void HandleBoardClick(const BoardLayout& layout);
  void HandlePanel(PanelAction action);
  void HandlePromotion(Size board_area);
  void Play(const Move& move);

  Areas CurrentAreas() const;
  Highlights CurrentHighlights() const;

  // Members are destroyed in reverse order, so the window outlives everything
  // that draws in it.
  std::unique_ptr<Window> window_;
  std::unique_ptr<BoardView> board_view_;
  std::unique_ptr<Gui> gui_;
  SidePanel side_panel_;

  Game game_;
  HumanPlayer player_;
  Color bottom_ = Color::kWhite;
};

}  // namespace chess2d

#endif  // CHESS2D_APP_APP_H_
