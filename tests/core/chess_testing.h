#ifndef CHESS2D_TESTS_CORE_CHESS_TESTING_H_
#define CHESS2D_TESTS_CORE_CHESS_TESTING_H_

#include <algorithm>
#include <catch2/catch_test_macros.hpp>
#include <string>
#include <string_view>
#include <vector>

#include "core/move_generation.h"
#include "core/position.h"

namespace chess2d {

// Reads a FEN that the test knows to be valid.
inline Position PositionFrom(std::string_view fen) {
  CAPTURE(fen);
  const std::optional<Position> position = Position::FromFen(fen);
  REQUIRE(position.has_value());
  return *position;
}

// Reads a move such as "e2e4" or "e7e8q".
inline Move MoveFrom(std::string_view text) {
  CAPTURE(text);
  const std::optional<Square> from = Square::FromName(text.substr(0, 2));
  const std::optional<Square> to = Square::FromName(text.substr(2, 2));
  REQUIRE(from.has_value());
  REQUIRE(to.has_value());
  if (text.size() == 4) return {*from, *to, std::nullopt};
  switch (text[4]) {
    case 'n':
      return {*from, *to, PieceType::kKnight};
    case 'b':
      return {*from, *to, PieceType::kBishop};
    case 'r':
      return {*from, *to, PieceType::kRook};
    default:
      return {*from, *to, PieceType::kQueen};
  }
}

// Returns where the piece on `from` can go, as sorted names: "a1 c1 d2".
inline std::string TargetsFrom(std::string_view fen, std::string_view from) {
  std::vector<std::string> names;
  for (const Move& move : LegalMoves(PositionFrom(fen))) {
    if (move.from.Name() == from) names.push_back(move.to.Name());
  }
  std::sort(names.begin(), names.end());
  std::string joined;
  for (const std::string& name : names) {
    if (!joined.empty()) joined += ' ';
    joined += name;
  }
  return joined;
}

}  // namespace chess2d

#endif  // CHESS2D_TESTS_CORE_CHESS_TESTING_H_
