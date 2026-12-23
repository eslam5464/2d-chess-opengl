#ifndef CHESS2D_CORE_CASTLING_RIGHTS_H_
#define CHESS2D_CORE_CASTLING_RIGHTS_H_

#include <array>

#include "core/piece.h"
#include "core/square.h"

namespace chess2d {

enum class CastlingSide { kKingSide, kQueenSide };

inline constexpr int kKingStartFile = 4;

constexpr int RookStartFile(CastlingSide side) {
  return side == CastlingSide::kKingSide ? kBoardSize - 1 : 0;
}

// The rank on which a side's king and rooks start the game.
constexpr int HomeRank(Color color) {
  return color == Color::kWhite ? 0 : kBoardSize - 1;
}

// Which castling moves are still allowed because neither the king nor that rook
// has moved. A right can exist while castling is impossible for the moment, for
// example because a piece is in the way.
class CastlingRights {
 public:
  bool Has(Color color, CastlingSide side) const {
    return rights_[Index(color, side)];
  }

  void Set(Color color, CastlingSide side, bool allowed) {
    rights_[Index(color, side)] = allowed;
  }

  bool operator==(const CastlingRights&) const = default;

 private:
  static size_t Index(Color color, CastlingSide side) {
    return static_cast<size_t>(color) * 2 + static_cast<size_t>(side);
  }

  std::array<bool, 4> rights_ = {};
};

}  // namespace chess2d

#endif  // CHESS2D_CORE_CASTLING_RIGHTS_H_
