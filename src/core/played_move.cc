#include "core/played_move.h"

#include "core/castling.h"
#include "core/move_generation.h"
#include "core/notation.h"

namespace chess2d {
namespace {

Threat ThreatIn(const Position& position) {
  if (!IsInCheck(position, position.side_to_move())) return Threat::kNone;
  return LegalMoves(position).empty() ? Threat::kCheckmate : Threat::kCheck;
}

}  // namespace

PlayedMove RecordMove(const Position& before, const Move& move) {
  const Piece piece = *before.PieceAt(move.from);
  const std::optional<Square> capture = before.CaptureSquare(move);
  PlayedMove played = {
      .move = move,
      .piece = piece,
      .captured = capture ? before.PieceAt(*capture) : std::nullopt,
      .is_en_passant = capture && *capture != move.to,
      .castling_rook = CastlingRookMove(piece.type, move),
      .threat = ThreatIn(before.After(move)),
      .notation = {},
  };
  played.notation = Notation(before, played);
  return played;
}

}  // namespace chess2d
