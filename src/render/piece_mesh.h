#ifndef CHESS2D_RENDER_PIECE_MESH_H_
#define CHESS2D_RENDER_PIECE_MESH_H_

#include "core/piece.h"
#include "render/geometry.h"
#include "render/mesh.h"

namespace chess2d {

// Adds a piece with its outline, as it looks on a square with this top left
// corner. The board and the side panel both use it, so a piece looks the same
// everywhere.
void AddPiece(Mesh& mesh, const Piece& piece, Point square, float square_size);

}  // namespace chess2d

#endif  // CHESS2D_RENDER_PIECE_MESH_H_
