#include "core/notation.h"

#include <cstdlib>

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

// Returns "+" if the move gives check, "#" if it gives checkmate.
std::string CheckMark(const Position& after) {
  if (!IsInCheck(after, after.side_to_move())) return "";
  return LegalMoves(after).empty() ? "#" : "+";
}

}  // namespace

std::string Notation(const Position& before, const Move& move) {
  const PieceType type = before.PieceAt(move.from)->type;
  const std::string check_mark = CheckMark(before.After(move));
  const int files_moved = move.to.file() - move.from.file();
  if (type == PieceType::kKing && std::abs(files_moved) == 2) {
    return (files_moved > 0 ? "O-O" : "O-O-O") + check_mark;
  }

  const bool is_pawn = type == PieceType::kPawn;
  // A pawn changes file only to capture. This includes en passant, where the
  // target square is empty.
  const bool is_capture =
      is_pawn ? files_moved != 0 : before.PieceAt(move.to).has_value();

  std::string text = PieceLetter(type);
  if (!is_pawn) {
    text += Disambiguation(before, move);
  } else if (is_capture) {
    text += move.from.Name().substr(0, 1);
  }
  if (is_capture) text += 'x';
  text += move.to.Name();
  if (move.promotion) text += '=' + PieceLetter(*move.promotion);
  return text + check_mark;
}

}  // namespace chess2d
