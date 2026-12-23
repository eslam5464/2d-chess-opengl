#ifndef CHESS2D_CORE_POSITION_H_
#define CHESS2D_CORE_POSITION_H_

#include <array>
#include <optional>
#include <string>
#include <string_view>

#include "core/castling_rights.h"
#include "core/move.h"
#include "core/piece.h"
#include "core/square.h"

namespace chess2d {

// The contents of all 64 squares, in the order of Square::index().
using Board = std::array<std::optional<Piece>, kSquareCount>;

// Everything needed to continue a game from one moment: where the pieces are,
// whose turn it is, and the few facts about earlier moves that still matter.
// A Position is a plain value. Copying it is cheap and copies are independent.
class Position {
 public:
  // Returns the position at the start of a game.
  static Position Start();

  // Reads Forsyth-Edwards Notation (FEN), the standard one-line text format for
  // positions. Returns nothing if the text is malformed or impossible, such as
  // a side without a king.
  static std::optional<Position> FromFen(std::string_view fen);

  std::string ToFen() const;

  // Returns the position after a move. The move must come from LegalMoves(); no
  // rules are checked here.
  Position After(const Move& move) const;

  // Returns where the piece stands that a legal move captures, or nothing if it
  // captures none. Only en passant captures beside the target square.
  std::optional<Square> CaptureSquare(const Move& move) const;

  // Returns the piece on a square, or nothing if the square is empty.
  std::optional<Piece> PieceAt(Square square) const {
    return board_[static_cast<size_t>(square.index())];
  }

  // Returns where a side's king stands. Every position has both kings.
  Square KingSquare(Color color) const;

  const Board& board() const { return board_; }
  const CastlingRights& castling_rights() const { return castling_; }

  // Returns the square a pawn just passed over with a double step, where an
  // enemy pawn may capture it.
  std::optional<Square> en_passant_target() const { return en_passant_target_; }

  // Counts moves by either side since the last capture or pawn move.
  int halfmove_clock() const { return halfmove_clock_; }

  Color side_to_move() const { return side_to_move_; }

 private:
  Position() = default;

  void UpdateCastlingRights(const Move& move, PieceType moved);

  std::optional<Piece>& At(Square square) {
    return board_[static_cast<size_t>(square.index())];
  }

  Board board_;
  Color side_to_move_ = Color::kWhite;
  CastlingRights castling_;
  std::optional<Square> en_passant_target_;
  int halfmove_clock_ = 0;
  int fullmove_number_ = 1;
};

}  // namespace chess2d

#endif  // CHESS2D_CORE_POSITION_H_
