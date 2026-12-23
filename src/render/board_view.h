#ifndef CHESS2D_RENDER_BOARD_VIEW_H_
#define CHESS2D_RENDER_BOARD_VIEW_H_

#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "core/move.h"
#include "core/position.h"
#include "core/square.h"
#include "render/board_layout.h"
#include "render/geometry.h"
#include "render/shader_program.h"
#include "render/vertex_buffer.h"

namespace chess2d {

// Squares to mark so that the player can see what is going on.
struct Highlights {
  std::optional<Move> last_move;
  std::optional<Square> selected;
  // Where the selected piece can go.
  std::vector<Square> targets;
  // The king that is in check.
  std::optional<Square> check;
};

// Draws a chess position. It only reads the position and never changes it.
// Needs an open Window for its whole life.
class BoardView {
 public:
  // Returns nullptr and fills in `error` if the graphics driver refuses our
  // shaders.
  static std::unique_ptr<BoardView> Create(std::string& error);

  // Fills the whole window with the board and its background.
  void Draw(const Position& position, const Highlights& highlights,
            const BoardLayout& layout, Size framebuffer);

 private:
  explicit BoardView(std::unique_ptr<ShaderProgram> shader);

  std::unique_ptr<ShaderProgram> shader_;
  VertexBuffer triangles_;
};

}  // namespace chess2d

#endif  // CHESS2D_RENDER_BOARD_VIEW_H_
