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

inline constexpr Rgb kDarkSquare = {0.42F, 0.56F, 0.46F};

// Squares to mark so that the player can see what is going on.
struct Highlights {
  // An earlier move that the player is looking at in the move list.
  std::optional<Move> inspected_move;
  std::optional<Move> last_move;
  std::optional<Square> selected;
  // Where the selected piece can go.
  std::vector<Square> targets;
  // The king that is in check.
  std::optional<Square> check;
};

// Turns a position into the triangles of the board, the marks and the pieces.
// This is what the board looks like; BoardView puts it on the screen. Pieces on
// `lifted` squares are left out, because they are in the air and drawn later.
Mesh BuildBoardMesh(const Position& position, const Highlights& highlights,
                    const std::vector<Square>& lifted,
                    const BoardLayout& layout);

}  // namespace chess2d

#endif  // CHESS2D_RENDER_BOARD_MESH_H_
