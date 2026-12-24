#include "core/move_description.h"

#include "core/names.h"

namespace chess2d {
namespace {

// Says what happened, without the details that need an explanation.
std::string SentenceFor(const PlayedMove& played) {
  const Move& move = played.move;
  const std::string name =
      NameOf(played.piece.color) + " " + NameOf(played.piece.type);
  if (played.castling_rook) return name + " castles to " + move.to.Name();
  if (played.captured) {
    return name + " takes " + NameOf(played.captured->type) + " on " +
           move.to.Name();
  }
  return name + " moves from " + move.from.Name() + " to " + move.to.Name();
}

std::vector<std::string> NotesFor(const PlayedMove& played) {
  std::vector<std::string> notes;
  if (played.is_en_passant) {
    notes.emplace_back(
        "En passant: it takes a pawn that just passed beside it");
  }
  if (played.castling_rook) {
    notes.push_back("The rook jumps over it to " +
                    played.castling_rook->to.Name());
  }
  if (played.move.promotion) {
    notes.push_back("It becomes a " + NameOf(*played.move.promotion));
  }

  const std::string king = NameOf(Opponent(played.piece.color)) + "'s king";
  switch (played.threat) {
    case Threat::kNone:
      break;
    case Threat::kCheck:
      notes.push_back("Check: " + king + " is attacked");
      break;
    case Threat::kCheckmate:
      notes.push_back("Checkmate: " + king + " cannot escape");
      break;
  }
  return notes;
}

}  // namespace

MoveDescription DescribeMove(const PlayedMove& played) {
  return {SentenceFor(played), NotesFor(played)};
}

}  // namespace chess2d
