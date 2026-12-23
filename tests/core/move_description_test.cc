#include "core/move_description.h"

#include <catch2/catch_test_macros.hpp>
#include <initializer_list>
#include <string>
#include <string_view>
#include <vector>

#include "core/game.h"
#include "tests/core/chess_testing.h"

namespace chess2d {
namespace {

using Notes = std::vector<std::string>;

// Plays all moves and returns the description of the last one.
MoveDescription DescribeLast(Game game,
                             std::initializer_list<std::string_view> moves) {
  for (const std::string_view move : moves) {
    CAPTURE(move);
    REQUIRE(game.Play(MoveFrom(move)));
  }
  return DescribeMove(game.history().back());
}

TEST_CASE("A move says which piece went where") {
  const MoveDescription move = DescribeLast(Game(), {"e2e4"});
  CHECK(move.sentence == "White pawn moves from e2 to e4");
  CHECK(move.notes.empty());
}

TEST_CASE("A capture says what was taken") {
  const MoveDescription move =
      DescribeLast(Game(), {"e2e4", "d7d5", "g1f3", "c8g4", "a2a3", "g4f3"});
  CHECK(move.sentence == "Black bishop takes knight on f3");
  CHECK(move.notes.empty());
}

TEST_CASE("En passant is explained") {
  // Moves from a game in which a player found this capture surprising.
  const MoveDescription move =
      DescribeLast(Game(), {"f2f4", "e7e5", "f4e5", "d7d5", "e5d6"});
  CHECK(move.sentence == "White pawn takes pawn on d6");
  CHECK(move.notes ==
        Notes{"En passant: it takes a pawn that just passed beside it"});
}

TEST_CASE("Castling says where the rook goes") {
  const Game game(PositionFrom("r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1"));
  const MoveDescription king_side = DescribeLast(game, {"e1g1"});
  CHECK(king_side.sentence == "White king castles to g1");
  CHECK(king_side.notes == Notes{"The rook jumps over it to f1"});

  const MoveDescription queen_side = DescribeLast(game, {"e1c1"});
  CHECK(queen_side.sentence == "White king castles to c1");
  CHECK(queen_side.notes == Notes{"The rook jumps over it to d1"});
}

TEST_CASE("Promotion says what the pawn becomes") {
  const Game game(PositionFrom("1r6/P7/7k/8/8/8/8/K7 w - - 0 1"));
  const MoveDescription move = DescribeLast(game, {"a7a8n"});
  CHECK(move.sentence == "White pawn moves from a7 to a8");
  CHECK(move.notes == Notes{"It becomes a knight"});

  const MoveDescription capture = DescribeLast(game, {"a7b8b"});
  CHECK(capture.sentence == "White pawn takes rook on b8");
}

TEST_CASE("Check and checkmate name the king") {
  const MoveDescription check = DescribeLast(Game(), {"e2e4", "d7d5", "f1b5"});
  CHECK(check.sentence == "White bishop moves from f1 to b5");
  CHECK(check.notes == Notes{"Check: Black's king is attacked"});

  // The shortest possible game.
  const MoveDescription checkmate =
      DescribeLast(Game(), {"f2f3", "e7e5", "g2g4", "d8h4"});
  CHECK(checkmate.notes == Notes{"Checkmate: White's king cannot escape"});
}

TEST_CASE("A move can need more than one note") {
  const Game game(PositionFrom("7k/P7/8/8/8/8/8/K7 w - - 0 1"));
  CHECK(DescribeLast(game, {"a7a8q"}).notes ==
        Notes{"It becomes a queen", "Check: Black's king is attacked"});
}

}  // namespace
}  // namespace chess2d
