#include "core/castling.h"

#include <cstdlib>

#include "core/castling_rights.h"

namespace chess2d {

std::optional<Move> CastlingRookMove(PieceType moved, const Move& move) {
  const int files_moved = move.to.file() - move.from.file();
  if (moved != PieceType::kKing || std::abs(files_moved) != 2) {
    return std::nullopt;
  }

  const bool is_king_side = files_moved > 0;
  const CastlingSide side =
      is_king_side ? CastlingSide::kKingSide : CastlingSide::kQueenSide;
  // The rook ends up on the square that the king passed over.
  return Move{.from = *Square::At(RookStartFile(side), move.from.rank()),
              .to = *move.from.Offset(is_king_side ? 1 : -1, 0),
              .promotion = std::nullopt};
}

}  // namespace chess2d
