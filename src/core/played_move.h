#ifndef CHESS2D_CORE_PLAYED_MOVE_H_
#define CHESS2D_CORE_PLAYED_MOVE_H_

#include <optional>
#include <string>

#include "core/move.h"
#include "core/piece.h"
#include "core/position.h"

namespace chess2d {

// What a move does to the enemy king.
enum class Threat { kNone, kCheck, kCheckmate };

// A move together with everything that happened when it was played. These facts
// are worked out once, so that everything that shows the move agrees.
struct PlayedMove {
  Move move;
  // The piece that moved. A promoted pawn is still a pawn here.
  Piece piece;
  std::optional<Piece> captured;
  bool is_en_passant;
  // Where the rook went, if this was castling.
  std::optional<Move> castling_rook;
  Threat threat;
  // The move in chess notation, such as "Nf3".
  std::string notation;
};

// Works out what happens when this legal move is played in this position.
PlayedMove RecordMove(const Position& before, const Move& move);

}  // namespace chess2d

#endif  // CHESS2D_CORE_PLAYED_MOVE_H_
