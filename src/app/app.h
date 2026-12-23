#ifndef CHESS2D_APP_APP_H_
#define CHESS2D_APP_APP_H_

#include <memory>
#include <optional>
#include <vector>

#include "ai/computer_player.h"
#include "app/frame_limiter.h"
#include "app/frame_rate.h"
#include "app/game_setup.h"
#include "app/gui.h"
#include "app/human_player.h"
#include "app/settings.h"
#include "app/side_panel.h"
#include "app/slide.h"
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
  // Where the board and the side panel are in the current window. Drawing the
  // board needs pixels; everything else uses window units, like the mouse.
  struct Areas {
    Size board_pixels;
    Point board_center;
    Point panel_corner;
    Size panel;
  };

  App(std::unique_ptr<Window> window, std::unique_ptr<BoardView> board_view,
      std::unique_ptr<Gui> gui);

  // Reacts to the mouse, then draws the result.
  void DrawFrame();

  void HandleMouse(const BoardLayout& layout);
  void HandlePanel(const Areas& areas);
  void HandlePromotion(Point board_center);

  // Plays a move. Pieces slide to their new square, except one that the player
  // has just dropped there.
  enum class Arrival { kSlides, kDropped };
  void Play(const Move& move, Arrival arrival);
  // Takes back the player's last move, and the computer's answer to it.
  void Undo();
  bool CanUndo() const;

  void StartGame(const GameSetup& setup);
  bool IsComputersTurn() const;
  // Asks the computer for a move when it is its turn, and plays the move once
  // it is ready.
  void LetComputerPlay();

  bool IsDragging() const;
  // Reports whether the picture changes even without new input.
  bool IsMoving() const { return IsDragging() || slide_.is_running(); }

  std::optional<Point> MousePixel() const;
  std::vector<LiftedPiece> LiftedPieces(const BoardLayout& layout) const;

  Areas CurrentAreas() const;
  Highlights CurrentHighlights() const;

  // Members are destroyed in reverse order, so the window outlives everything
  // that draws in it.
  std::unique_ptr<Window> window_;
  std::unique_ptr<BoardView> board_view_;
  std::unique_ptr<Gui> gui_;
  SidePanel side_panel_;

  Game game_;
  GameSetup setup_;
  ComputerPlayer computer_;
  HumanPlayer player_;
  Slide slide_;
  Settings settings_;
  FrameLimiter frame_limiter_;
  FrameRate frame_rate_;
  Color bottom_ = Color::kWhite;
};

}  // namespace chess2d

#endif  // CHESS2D_APP_APP_H_
