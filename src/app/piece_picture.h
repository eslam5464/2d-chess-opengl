#ifndef CHESS2D_APP_PIECE_PICTURE_H_
#define CHESS2D_APP_PIECE_PICTURE_H_

#include <vector>

#include "core/piece.h"
#include "render/geometry.h"

struct ImDrawList;

namespace chess2d {

// Draws a piece as it looks on a board square with this top left corner, in
// window units.
void DrawPiece(ImDrawList& draw_list, const Piece& piece, Point top_left,
               float square_size);

// Returns the size of a square whose piece is as high as a line of text.
float PictureSize();

// Places small pictures of pieces in the current row, on a strip in the colour
// of the board, because black pieces are hard to see on the dark panel. `step`
// is the distance between them; less than PictureSize() makes them overlap.
void PiecePictures(const std::vector<Piece>& pieces, float step);

// Places one picture, like a word of text.
void PiecePicture(const Piece& piece);

}  // namespace chess2d

#endif  // CHESS2D_APP_PIECE_PICTURE_H_
