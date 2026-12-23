#ifndef CHESS2D_RENDER_BOARD_MESH_H_
#define CHESS2D_RENDER_BOARD_MESH_H_

#include <optional>
#include <vector>

#include "core/move.h"
#include "core/position.h"
#include "core/square.h"
#include "render/board_layout.h"
#include "render/mesh.h"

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

// Turns a position into the triangles of the board, the marks and the pieces.
// This is what the board looks like; BoardView puts it on the screen.
Mesh BuildBoardMesh(const Position& position, const Highlights& highlights,
                    const BoardLayout& layout);

}  // namespace chess2d

#endif  // CHESS2D_RENDER_BOARD_MESH_H_
