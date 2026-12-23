#ifndef CHESS2D_APP_APP_H_
#define CHESS2D_APP_APP_H_

#include <memory>
#include <optional>
#include <vector>

#include "app/frame_limiter.h"
#include "app/frame_rate.h"
#include "app/game_setup.h"
#include "app/gui.h"
#include "app/human_player.h"
#include "app/match.h"
#include "app/settings.h"
#include "app/side_panel.h"
#include "app/slide.h"
#include "app/window.h"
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
  // Draws the side panel and does what the player asked for there. Returns the
  // move in the list that the mouse rests on.
  std::optional<Move> HandlePanel(const Areas& areas);
  void HandlePromotion(Point board_center);

  // Plays a move. Pieces slide to their new square, except one that the player
  // has just dropped there.
  enum class Arrival { kSlides, kDropped };
  void Play(const Move& move, Arrival arrival);
  void Undo();

  void StartGame(const GameSetup& setup);
  // Plays the computer's move once it has found one.
  void LetComputerPlay();
  // Slides pieces that have already moved in the game, if the player wants
  // that. Replaces an older slide, which would now move the wrong piece.
  void StartSlide(std::vector<Move> moves);

  bool IsDragging() const;
  // Reports whether the picture changes even without new input.
  bool IsMoving() const { return IsDragging() || slide_.is_running(); }

  std::optional<Point> MousePixel() const;
  std::vector<LiftedPiece> LiftedPieces(const BoardLayout& layout) const;

  Areas CurrentAreas() const;
  Highlights CurrentHighlights(const std::optional<Move>& hovered_move) const;

  // Members are destroyed in reverse order, so the window outlives everything
  // that draws in it.
  std::unique_ptr<Window> window_;
  std::unique_ptr<BoardView> board_view_;
  std::unique_ptr<Gui> gui_;
  SidePanel side_panel_;

  Match match_;
  HumanPlayer player_;
  Slide slide_;
  Settings settings_;
  FrameLimiter frame_limiter_;
  FrameRate frame_rate_;
  Color bottom_ = Color::kWhite;
};

}  // namespace chess2d

#endif  // CHESS2D_APP_APP_H_
