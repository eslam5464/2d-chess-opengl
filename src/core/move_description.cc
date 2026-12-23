#include "core/move_description.h"

#include <optional>

#include "core/castling.h"
#include "core/move_generation.h"
#include "core/names.h"

namespace chess2d {
namespace {

// Says what happened, without the details that need an explanation.
std::string SentenceFor(const Position& before, const Move& move) {
  const Piece piece = *before.PieceAt(move.from);
  const std::string name = NameOf(piece.color) + " " + NameOf(piece.type);
  if (CastlingRookMove(piece.type, move)) {
    return name + " castles to " + move.to.Name();
  }
  if (const std::optional<Square> square = before.CaptureSquare(move)) {
    const PieceType captured = before.PieceAt(*square)->type;
    return name + " takes " + NameOf(captured) + " on " + move.to.Name();
  }
  return name + " moves from " + move.from.Name() + " to " + move.to.Name();
}

std::vector<std::string> NotesFor(const Position& before, const Move& move) {
  std::vector<std::string> notes;
  const std::optional<Square> capture = before.CaptureSquare(move);
  if (capture && *capture != move.to) {
    notes.emplace_back(
        "En passant: it takes a pawn that just passed beside it");
  }
  const PieceType type = before.PieceAt(move.from)->type;
  if (const std::optional<Move> rook = CastlingRookMove(type, move)) {
    notes.push_back("The rook jumps over it to " + rook->to.Name());
  }
  if (move.promotion) {
    notes.push_back("It becomes a " + NameOf(*move.promotion));
  }

  const Position after = before.After(move);
  const Color opponent = after.side_to_move();
  if (IsInCheck(after, opponent)) {
    const std::string king = NameOf(opponent) + "'s king";
    notes.push_back(LegalMoves(after).empty()
                        ? "Checkmate: " + king + " cannot escape"
                        : "Check: " + king + " is attacked");
  }
  return notes;
}

}  // namespace

MoveDescription DescribeMove(const Position& before, const Move& move) {
  return {SentenceFor(before, move), NotesFor(before, move)};
}

}  // namespace chess2d
