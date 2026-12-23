#ifndef CHESS2D_APP_GUI_H_
#define CHESS2D_APP_GUI_H_

#include <memory>
#include <optional>

#include "app/window.h"
#include "render/geometry.h"

namespace chess2d {

// Owns Dear ImGui, the library that draws buttons and text and reads the mouse.
// Every frame describes all buttons again between BeginFrame() and Render().
// Needs `window` for its whole life. Only one may exist at a time.
class Gui {
 public:
  // Returns nullptr if the library cannot use the graphics driver.
  static std::unique_ptr<Gui> Create(const Window& window);

  ~Gui();
  Gui(const Gui&) = delete;
  Gui& operator=(const Gui&) = delete;

  // Reads the mouse and starts a new frame.
  void BeginFrame();

  // Draws everything described since BeginFrame() over the current picture.
  void Render();

  // Returns where the left mouse button was just pressed, in window units.
  // Returns nothing if it was not, or if a panel or button is there.
  std::optional<Point> ClickOutsidePanels() const;

  // Reports whether mouse input is still waiting for the next frame. The
  // library spreads quick input over several frames, so that a fast click is
  // not lost.
  bool HasWaitingInput() const;

  // Returns how much larger than normal the user wants things on this screen.
  // Multiply sizes in window units by it.
  float scale() const { return scale_; }

 private:
  explicit Gui(float scale);

  float scale_;
};

}  // namespace chess2d

#endif  // CHESS2D_APP_GUI_H_
