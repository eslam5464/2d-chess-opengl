#include "core/move_generation.h"

#include <algorithm>
#include <array>
#include <optional>
#include <span>

namespace chess2d {
namespace {

struct Step {
  int files;
  int ranks;
};

constexpr std::array<Step, 4> kStraightSteps = {
    {{1, 0}, {-1, 0}, {0, 1}, {0, -1}}};
constexpr std::array<Step, 4> kDiagonalSteps = {
    {{1, 1}, {1, -1}, {-1, 1}, {-1, -1}}};
constexpr std::array<Step, 8> kKingSteps = {
    {{1, 0}, {-1, 0}, {0, 1}, {0, -1}, {1, 1}, {1, -1}, {-1, 1}, {-1, -1}}};
constexpr std::array<Step, 8> kKnightSteps = {
    {{1, 2}, {2, 1}, {2, -1}, {1, -2}, {-1, -2}, {-2, -1}, {-2, 1}, {-1, 2}}};

constexpr int PawnStartRank(Color color) {
  return color == Color::kWhite ? 1 : kBoardSize - 2;
}

bool HasPiece(const Position& position, std::optional<Square> square,
              Piece piece) {
  return square && position.PieceAt(*square) == piece;
}

// Returns the first piece met when walking from a square in one direction.
std::optional<Piece> FirstPieceInDirection(const Position& position,
                                           Square from, Step step) {
  std::optional<Square> square = from.Offset(step.files, step.ranks);
  while (square) {
    if (const std::optional<Piece> piece = position.PieceAt(*square)) {
      return piece;
    }
    square = square->Offset(step.files, step.ranks);
  }
  return std::nullopt;
}

bool IsReachedByStep(const Position& position, Square target,
                     std::span<const Step> steps, Piece attacker) {
  return std::any_of(steps.begin(), steps.end(), [&](Step step) {
    return HasPiece(position, target.Offset(step.files, step.ranks), attacker);
  });
}

// `slider` is the piece that moves only in these directions. A queen can too.
bool IsReachedBySlide(const Position& position, Square target,
                      std::span<const Step> steps, Piece slider) {
  const Piece queen{PieceType::kQueen, slider.color};
  return std::any_of(steps.begin(), steps.end(), [&](Step step) {
    const std::optional<Piece> piece =
        FirstPieceInDirection(position, target, step);
    return piece == slider || piece == queen;
  });
}

// Reports whether a side attacks a square. Looks outward from the square,
// which is simpler than generating every move of the attacking side.
bool IsAttacked(const Position& position, Square target, Color by) {
  const int pawn_ranks = -PawnDirection(by);
  const std::array<Step, 2> pawn_steps = {{{-1, pawn_ranks}, {1, pawn_ranks}}};

  return IsReachedByStep(position, target, pawn_steps,
                         {PieceType::kPawn, by}) ||
         IsReachedByStep(position, target, kKnightSteps,
                         {PieceType::kKnight, by}) ||
         IsReachedByStep(position, target, kKingSteps,
                         {PieceType::kKing, by}) ||
         IsReachedBySlide(position, target, kDiagonalSteps,
                          {PieceType::kBishop, by}) ||
         IsReachedBySlide(position, target, kStraightSteps,
                          {PieceType::kRook, by});
}

// Collects moves that follow each piece's movement pattern. These may still
// leave the mover's own king in check, so LegalMoves() filters them.
class MoveCollector {
 public:
  explicit MoveCollector(const Position& position)
      : position_(position), color_(position.side_to_move()) {}

  std::vector<Move> Collect() {
    for (int index = 0; index < kSquareCount; ++index) {
      const Square square = *Square::At(index % kBoardSize, index / kBoardSize);
      const std::optional<Piece> piece = position_.PieceAt(square);
      if (piece && piece->color == color_) AddPieceMoves(square, piece->type);
    }
    return std::move(moves_);
  }

 private:
  void AddPieceMoves(Square from, PieceType type) {
    switch (type) {
      case PieceType::kPawn:
        AddPawnMoves(from);
        break;
      case PieceType::kKnight:
        AddSteps(from, kKnightSteps);
        break;
      case PieceType::kBishop:
        AddSlides(from, kDiagonalSteps);
        break;
      case PieceType::kRook:
        AddSlides(from, kStraightSteps);
        break;
      case PieceType::kQueen:
        AddSlides(from, kDiagonalSteps);
        AddSlides(from, kStraightSteps);
        break;
      case PieceType::kKing:
        AddSteps(from, kKingSteps);
        AddCastling(from, CastlingSide::kKingSide);
        AddCastling(from, CastlingSide::kQueenSide);
        break;
    }
  }

  bool IsEmpty(Square square) const { return !position_.PieceAt(square); }

  bool HasEnemy(Square square) const {
    const std::optional<Piece> piece = position_.PieceAt(square);
    return piece && piece->color != color_;
  }

  void AddSteps(Square from, std::span<const Step> steps) {
    for (const Step step : steps) {
      const std::optional<Square> to = from.Offset(step.files, step.ranks);
      if (to && (IsEmpty(*to) || HasEnemy(*to))) Add(from, *to);
    }
  }

  void AddSlides(Square from, std::span<const Step> steps) {
    for (const Step step : steps) {
      std::optional<Square> to = from.Offset(step.files, step.ranks);
      while (to && IsEmpty(*to)) {
        Add(from, *to);
        to = to->Offset(step.files, step.ranks);
      }
      if (to && HasEnemy(*to)) Add(from, *to);
    }
  }

  // Whether the king would land in check is left to LegalMoves(), as for any
  // other move.
  void AddCastling(Square king, CastlingSide side) {
    if (!position_.castling_rights().Has(color_, side)) return;

    const int direction = side == CastlingSide::kKingSide ? 1 : -1;
    for (int file = king.file() + direction; file != RookStartFile(side);
         file += direction) {
      if (!IsEmpty(*Square::At(file, king.rank()))) return;
    }

    const Square passed_over = *king.Offset(direction, 0);
    const Color enemy = Opponent(color_);
    if (IsAttacked(position_, king, enemy) ||
        IsAttacked(position_, passed_over, enemy)) {
      return;
    }
    Add(king, *king.Offset(2 * direction, 0));
  }

  void AddPawnMoves(Square from) {
    const int forward = PawnDirection(color_);

    const std::optional<Square> one = from.Offset(0, forward);
    if (one && IsEmpty(*one)) {
      AddPawnMove(from, *one);
      const std::optional<Square> two = from.Offset(0, 2 * forward);
      if (from.rank() == PawnStartRank(color_) && IsEmpty(*two)) {
        AddPawnMove(from, *two);
      }
    }

    for (const int side : {-1, 1}) {
      const std::optional<Square> to = from.Offset(side, forward);
      if (to && (HasEnemy(*to) || to == position_.en_passant_target())) {
        AddPawnMove(from, *to);
      }
    }
  }

  void AddPawnMove(Square from, Square to) {
    if (to.rank() != HomeRank(Opponent(color_))) {
      Add(from, to);
      return;
    }
    for (const PieceType type : {PieceType::kQueen, PieceType::kRook,
                                 PieceType::kBishop, PieceType::kKnight}) {
      moves_.push_back({from, to, type});
    }
  }

  void Add(Square from, Square to) {
    moves_.push_back({from, to, std::nullopt});
  }

  const Position& position_;
  const Color color_;
  std::vector<Move> moves_;
};

}  // namespace

std::vector<Move> LegalMoves(const Position& position) {
  const Color mover = position.side_to_move();
  std::vector<Move> moves = MoveCollector(position).Collect();
  std::erase_if(moves, [&](const Move& move) {
    return IsInCheck(position.After(move), mover);
  });
  return moves;
}

bool IsInCheck(const Position& position, Color color) {
  return IsAttacked(position, position.KingSquare(color), Opponent(color));
}

std::vector<Move> LegalMovesFrom(const Position& position, Square from) {
  std::vector<Move> moves = LegalMoves(position);
  std::erase_if(moves, [from](const Move& move) { return move.from != from; });
  return moves;
}

}  // namespace chess2d
