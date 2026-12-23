#include "core/material.h"

#include <catch2/catch_test_macros.hpp>

#include "tests/core/chess_testing.h"

namespace chess2d {
namespace {

TEST_CASE("Nobody is ahead at the start") {
  CHECK(MaterialLead(Position::Start(), Color::kWhite) == 0);
}

TEST_CASE("The lead uses the usual values of the pieces") {
  // White has a queen (9) and a pawn (1), Black a rook (5) and a knight (3).
  const Position position =
      PositionFrom("1r2k1n1/8/8/8/8/8/4P3/3QK3 w - - 0 1");
  CHECK(MaterialLead(position, Color::kWhite) == 2);
  CHECK(MaterialLead(position, Color::kBlack) == -2);
  // A bishop is worth as much as a knight.
  CHECK(MaterialLead(PositionFrom("4k1n1/8/8/8/8/8/8/4KB2 w - - 0 1"),
                     Color::kWhite) == 0);
}

}  // namespace
}  // namespace chess2d
