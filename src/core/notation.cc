#include "core/notation.h"

#include "core/move_generation.h"

namespace chess2d {
namespace {

std::string PieceLetter(PieceType type) {
  switch (type) {
    case PieceType::kPawn:
      return "";
    case PieceType::kKnight:
      return "N";
    case PieceType::kBishop:
      return "B";
    case PieceType::kRook:
      return "R";
    case PieceType::kQueen:
      return "Q";
    case PieceType::kKing:
      return "K";
  }
  return "";
}

// Returns the part of the starting square needed to tell the moving piece from
// others of its kind that could go to the same square. Usually that is nothing.
std::string Disambiguation(const Position& before, const Move& move) {
  bool is_ambiguous = false;
  bool shares_file = false;
  bool shares_rank = false;
  for (const Move& other : LegalMoves(before)) {
    if (other.to != move.to || other.from == move.from) continue;
    if (before.PieceAt(other.from) != before.PieceAt(move.from)) continue;
    is_ambiguous = true;
    shares_file |= other.from.file() == move.from.file();
    shares_rank |= other.from.rank() == move.from.rank();
  }
  std::string name = move.from.Name();
  if (!is_ambiguous) return "";
  if (!shares_file) return name.substr(0, 1);
  if (!shares_rank) return name.substr(1, 1);
  return name;
}

std::string CheckMark(Threat threat) {
  switch (threat) {
    case Threat::kNone:
      return "";
    case Threat::kCheck:
      return "+";
    case Threat::kCheckmate:
      return "#";
  }
  return "";
}

}  // namespace

std::string Notation(const Position& before, const PlayedMove& played) {
  const Move& move = played.move;
  const std::string check_mark = CheckMark(played.threat);
  if (played.castling_rook) {
    const bool is_king_side = move.to.file() > move.from.file();
    return (is_king_side ? "O-O" : "O-O-O") + check_mark;
  }

  std::string text = PieceLetter(played.piece.type);
  if (played.piece.type != PieceType::kPawn) {
    text += Disambiguation(before, move);
  } else if (played.captured) {
    text += move.from.Name().substr(0, 1);
  }
  if (played.captured) text += 'x';
  text += move.to.Name();
  if (move.promotion) text += '=' + PieceLetter(*move.promotion);
  return text + check_mark;
}

}  // namespace chess2d
