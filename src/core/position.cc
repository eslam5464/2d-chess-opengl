#include "core/position.h"

#include <algorithm>
#include <charconv>
#include <cstdlib>
#include <vector>

namespace chess2d {
namespace {

constexpr std::string_view kStartFen =
    "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

// Indexed by PieceType.
constexpr std::string_view kPieceLetters = "pnbrqk";

constexpr int kFirstRank = 0;
constexpr int kLastRank = kBoardSize - 1;

struct CastlingLetter {
  char letter;
  Color color;
  CastlingSide side;
};

// In the order that FEN writes them.
constexpr std::array<CastlingLetter, 4> kCastlingLetters = {{
    {'K', Color::kWhite, CastlingSide::kKingSide},
    {'Q', Color::kWhite, CastlingSide::kQueenSide},
    {'k', Color::kBlack, CastlingSide::kKingSide},
    {'q', Color::kBlack, CastlingSide::kQueenSide},
}};

char ToLetter(const Piece& piece) {
  const char letter = kPieceLetters[static_cast<size_t>(piece.type)];
  return piece.color == Color::kWhite ? static_cast<char>(letter - 'a' + 'A')
                                      : letter;
}

std::optional<Piece> ToPiece(char letter) {
  const bool is_white = letter >= 'A' && letter <= 'Z';
  const char lower = is_white ? static_cast<char>(letter - 'A' + 'a') : letter;
  const size_t type = kPieceLetters.find(lower);
  if (type == std::string_view::npos) return std::nullopt;
  return Piece{static_cast<PieceType>(type),
               is_white ? Color::kWhite : Color::kBlack};
}

std::vector<std::string_view> Split(std::string_view text, char separator) {
  std::vector<std::string_view> parts;
  while (true) {
    const size_t end = text.find(separator);
    parts.push_back(text.substr(0, end));
    if (end == std::string_view::npos) return parts;
    text.remove_prefix(end + 1);
  }
}

// Reads a whole number that is at least `minimum`.
std::optional<int> ParseNumber(std::string_view text, int minimum) {
  int value = 0;
  const char* end = text.data() + text.size();
  const auto [stop, error] = std::from_chars(text.data(), end, value);
  if (error != std::errc() || stop != end || value < minimum) {
    return std::nullopt;
  }
  return value;
}

const std::optional<Piece>& PieceOn(const Board& board, Square square) {
  return board[static_cast<size_t>(square.index())];
}

bool HasPiece(const Board& board, std::optional<Square> square, Piece piece) {
  return square && PieceOn(board, *square) == piece;
}

// Fills one rank from text such as "r3k2r", where digits count empty squares.
bool ParseRank(std::string_view text, int rank, Board& board) {
  int file = 0;
  for (const char c : text) {
    if (c >= '1' && c <= '8') {
      file += c - '0';
      continue;
    }
    const std::optional<Piece> piece = ToPiece(c);
    const std::optional<Square> square = Square::At(file, rank);
    if (!piece || !square) return false;
    board[static_cast<size_t>(square->index())] = piece;
    ++file;
  }
  return file == kBoardSize;
}

bool HasPossiblePieces(const Board& board) {
  for (const Color color : {Color::kWhite, Color::kBlack}) {
    const Piece king{PieceType::kKing, color};
    if (std::count(board.begin(), board.end(), king) != 1) return false;

    const Piece pawn{PieceType::kPawn, color};
    for (int file = 0; file < kBoardSize; ++file) {
      if (HasPiece(board, Square::At(file, kFirstRank), pawn)) return false;
      if (HasPiece(board, Square::At(file, kLastRank), pawn)) return false;
    }
  }
  return true;
}

std::optional<Board> ParseBoard(std::string_view text) {
  const std::vector<std::string_view> ranks = Split(text, '/');
  if (ranks.size() != kBoardSize) return std::nullopt;

  Board board;
  int rank = kLastRank;  // FEN lists the ranks from Black's side down.
  for (const std::string_view rank_text : ranks) {
    if (!ParseRank(rank_text, rank, board)) return std::nullopt;
    --rank;
  }
  if (!HasPossiblePieces(board)) return std::nullopt;
  return board;
}

std::optional<Color> ParseColor(std::string_view text) {
  if (text == "w") return Color::kWhite;
  if (text == "b") return Color::kBlack;
  return std::nullopt;
}

std::optional<CastlingLetter> FindCastlingLetter(char letter) {
  for (const CastlingLetter& entry : kCastlingLetters) {
    if (entry.letter == letter) return entry;
  }
  return std::nullopt;
}

std::optional<CastlingRights> ParseCastling(std::string_view text,
                                            const Board& board) {
  CastlingRights rights;
  if (text == "-") return rights;
  if (text.empty()) return std::nullopt;

  for (const char c : text) {
    const std::optional<CastlingLetter> found = FindCastlingLetter(c);
    if (!found) return std::nullopt;

    const int rank = HomeRank(found->color);
    if (!HasPiece(board, Square::At(kKingStartFile, rank),
                  {PieceType::kKing, found->color}) ||
        !HasPiece(board, Square::At(RookStartFile(found->side), rank),
                  {PieceType::kRook, found->color})) {
      return std::nullopt;
    }
    rights.Set(found->color, found->side, true);
  }
  return rights;
}

// Checks that an enemy pawn could just have passed over `target`.
bool IsPossibleEnPassant(Square target, Color side_to_move,
                         const Board& board) {
  const int target_rank = side_to_move == Color::kWhite ? 5 : 2;
  return target.rank() == target_rank && !PieceOn(board, target) &&
         HasPiece(board, target.Offset(0, -PawnDirection(side_to_move)),
                  {PieceType::kPawn, Opponent(side_to_move)});
}

std::string BoardToFen(const Board& board) {
  std::string fen;
  for (int rank = kLastRank; rank >= kFirstRank; --rank) {
    int empty = 0;
    for (int file = 0; file < kBoardSize; ++file) {
      const std::optional<Piece>& piece =
          PieceOn(board, *Square::At(file, rank));
      if (!piece) {
        ++empty;
        continue;
      }
      if (empty > 0) fen += std::to_string(empty);
      empty = 0;
      fen += ToLetter(*piece);
    }
    if (empty > 0) fen += std::to_string(empty);
    if (rank > kFirstRank) fen += '/';
  }
  return fen;
}

std::string CastlingToFen(const CastlingRights& rights) {
  std::string fen;
  for (const CastlingLetter& entry : kCastlingLetters) {
    if (rights.Has(entry.color, entry.side)) fen += entry.letter;
  }
  return fen.empty() ? "-" : fen;
}

}  // namespace

Position Position::Start() { return *FromFen(kStartFen); }

std::optional<Position> Position::FromFen(std::string_view fen) {
  const std::vector<std::string_view> fields = Split(fen, ' ');
  if (fields.size() != 6) return std::nullopt;

  const std::optional<Board> board = ParseBoard(fields[0]);
  const std::optional<Color> side_to_move = ParseColor(fields[1]);
  if (!board || !side_to_move) return std::nullopt;

  const std::optional<CastlingRights> castling =
      ParseCastling(fields[2], *board);
  const std::optional<Square> en_passant = Square::FromName(fields[3]);
  const std::optional<int> halfmove_clock = ParseNumber(fields[4], 0);
  const std::optional<int> fullmove_number = ParseNumber(fields[5], 1);
  if (!castling || !halfmove_clock || !fullmove_number) return std::nullopt;

  const bool en_passant_is_valid =
      en_passant ? IsPossibleEnPassant(*en_passant, *side_to_move, *board)
                 : fields[3] == "-";
  if (!en_passant_is_valid) return std::nullopt;

  Position position;
  position.board_ = *board;
  position.side_to_move_ = *side_to_move;
  position.castling_ = *castling;
  position.en_passant_target_ = en_passant;
  position.halfmove_clock_ = *halfmove_clock;
  position.fullmove_number_ = *fullmove_number;
  return position;
}

Position Position::After(const Move& move) const {
  const PieceType moved = PieceAt(move.from)->type;
  const bool is_capture = PieceAt(move.to).has_value();
  const bool is_castling = moved == PieceType::kKing &&
                           std::abs(move.to.file() - move.from.file()) == 2;

  const bool is_en_passant =
      moved == PieceType::kPawn && move.to == en_passant_target_;
  const bool is_double_step = moved == PieceType::kPawn &&
                              std::abs(move.to.rank() - move.from.rank()) == 2;

  Position next = *this;
  next.At(move.to) = next.At(move.from);
  next.At(move.from) = std::nullopt;
  if (move.promotion) next.At(move.to)->type = *move.promotion;
  if (is_castling) next.MoveCastlingRook(move);
  if (is_en_passant) {
    // The captured pawn is beside the capturing one, not on the target square.
    next.At(*Square::At(move.to.file(), move.from.rank())) = std::nullopt;
  }
  next.UpdateCastlingRights(move, moved);
  next.en_passant_target_ = std::nullopt;
  if (is_double_step) {
    next.en_passant_target_ = move.from.Offset(0, PawnDirection(side_to_move_));
  }

  const bool restarts_clock = is_capture || moved == PieceType::kPawn;
  next.halfmove_clock_ = restarts_clock ? 0 : halfmove_clock_ + 1;
  if (side_to_move_ == Color::kBlack) ++next.fullmove_number_;
  next.side_to_move_ = Opponent(side_to_move_);
  return next;
}

// The rook ends up on the square that the king passed over.
void Position::MoveCastlingRook(const Move& move) {
  const bool is_king_side = move.to.file() > move.from.file();
  const CastlingSide side =
      is_king_side ? CastlingSide::kKingSide : CastlingSide::kQueenSide;
  const Square rook_from = *Square::At(RookStartFile(side), move.from.rank());
  const Square rook_to = *move.from.Offset(is_king_side ? 1 : -1, 0);
  At(rook_to) = At(rook_from);
  At(rook_from) = std::nullopt;
}

void Position::UpdateCastlingRights(const Move& move, PieceType moved) {
  for (const CastlingLetter& entry : kCastlingLetters) {
    const bool king_moved =
        moved == PieceType::kKing && entry.color == side_to_move_;
    // A move from or to the corner means the rook moved or was captured.
    const Square corner =
        *Square::At(RookStartFile(entry.side), HomeRank(entry.color));
    if (king_moved || move.from == corner || move.to == corner) {
      castling_.Set(entry.color, entry.side, false);
    }
  }
}

Square Position::KingSquare(Color color) const {
  const Piece king{PieceType::kKing, color};
  const auto found = std::find(board_.begin(), board_.end(), king);
  const int index = static_cast<int>(found - board_.begin());
  return *Square::At(index % kBoardSize, index / kBoardSize);
}

std::string Position::ToFen() const {
  return BoardToFen(board_) + (side_to_move_ == Color::kWhite ? " w " : " b ") +
         CastlingToFen(castling_) + ' ' +
         (en_passant_target_ ? en_passant_target_->Name() : "-") + ' ' +
         std::to_string(halfmove_clock_) + ' ' +
         std::to_string(fullmove_number_);
}

}  // namespace chess2d
