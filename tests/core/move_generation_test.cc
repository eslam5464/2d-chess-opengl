#include "core/move_generation.h"

#include <catch2/catch_test_macros.hpp>

#include "tests/core/chess_testing.h"

namespace chess2d {
namespace {

TEST_CASE("A knight jumps in an L shape and stays on the board") {
  CHECK(TargetsFrom("7k/8/8/8/3N4/8/8/7K w - - 0 1", "d4") ==
        "b3 b5 c2 c6 e2 e6 f3 f5");
  CHECK(TargetsFrom("7k/8/8/8/8/8/8/N6K w - - 0 1", "a1") == "b3 c2");
  // The 2019 version could not make the move from b3 to a1.
  CHECK(TargetsFrom("7k/8/8/8/8/1N6/8/7K w - - 0 1", "b3") ==
        "a1 a5 c1 c5 d2 d4");
}

TEST_CASE("A rook stops at the first piece in its way") {
  CHECK(TargetsFrom("7k/8/8/1p6/8/8/1R1P4/7K w - - 0 1", "b2") ==
        "a2 b1 b3 b4 b5 c2");
  // The 2019 version let this rook jump over its own pawn.
  CHECK(TargetsFrom("7k/8/8/8/8/8/P7/RN5K w - - 0 1", "a1").empty());
}

TEST_CASE("Bishops and queens move along diagonals") {
  CHECK(TargetsFrom("k7/8/1p6/8/3B4/8/1P6/7K w - - 0 1", "d4") ==
        "b6 c3 c5 e3 e5 f2 f6 g1 g7 h8");
  CHECK(TargetsFrom("7k/8/8/8/8/2P5/PP6/Q6K w - - 0 1", "a1") ==
        "b1 c1 d1 e1 f1 g1");
}

TEST_CASE("A king moves one square in any direction") {
  CHECK(TargetsFrom("7k/8/8/8/3K4/8/8/8 w - - 0 1", "d4") ==
        "c3 c4 c5 d3 d5 e3 e4 e5");
}

TEST_CASE("A pawn moves forward and captures diagonally") {
  CHECK(TargetsFrom("7k/8/8/8/8/8/4P3/7K w - - 0 1", "e2") == "e3 e4");
  CHECK(TargetsFrom("7k/8/8/8/8/4P3/8/7K w - - 0 1", "e3") == "e4");
  CHECK(TargetsFrom("7k/8/8/8/8/3p1p2/4P3/7K w - - 0 1", "e2") ==
        "d3 e3 e4 f3");
  CHECK(TargetsFrom("7k/8/8/8/8/4p3/4P3/7K w - - 0 1", "e2").empty());
  CHECK(TargetsFrom("7k/8/8/8/4p3/8/4P3/7K w - - 0 1", "e2") == "e3");
  CHECK(TargetsFrom("7k/4p3/8/8/8/8/8/7K b - - 0 1", "e7") == "e5 e6");
}

TEST_CASE("Only the side to move has moves") {
  CHECK(TargetsFrom("7k/4p3/8/8/8/8/4P3/7K w - - 0 1", "e7").empty());
}

TEST_CASE("The moves of one piece can be asked for on their own") {
  const Position start = Position::Start();
  CHECK(LegalMovesFrom(start, *Square::FromName("b1")).size() == 2);
  // A blocked piece, an empty square and an enemy piece.
  CHECK(LegalMovesFrom(start, *Square::FromName("a1")).empty());
  CHECK(LegalMovesFrom(start, *Square::FromName("e4")).empty());
  CHECK(LegalMovesFrom(start, *Square::FromName("b8")).empty());
}

TEST_CASE("Check is detected from every kind of piece") {
  CHECK(
      IsInCheck(PositionFrom("4r2k/8/8/8/8/8/8/4K3 w - - 0 1"), Color::kWhite));
  CHECK(
      IsInCheck(PositionFrom("7k/8/8/b7/8/8/8/4K3 w - - 0 1"), Color::kWhite));
  CHECK(
      IsInCheck(PositionFrom("7k/8/8/8/8/3n4/8/4K3 w - - 0 1"), Color::kWhite));
  CHECK(
      IsInCheck(PositionFrom("7k/8/8/8/8/8/3p4/4K3 w - - 0 1"), Color::kWhite));
  // A pawn does not attack straight ahead, and a blocked rook does not reach.
  CHECK_FALSE(
      IsInCheck(PositionFrom("7k/8/8/8/8/8/4p3/4K3 w - - 0 1"), Color::kWhite));
  CHECK_FALSE(IsInCheck(PositionFrom("4r2k/8/8/4P3/8/8/8/4K3 w - - 0 1"),
                        Color::kWhite));
}

TEST_CASE("A move may not leave the king in check") {
  // The bishop is pinned to its king by the rook.
  CHECK(TargetsFrom("4r2k/8/8/8/8/8/4B3/4K3 w - - 0 1", "e2").empty());
  // The king may not step onto, or back along, the rook's file.
  CHECK(TargetsFrom("4r2k/8/8/8/8/8/8/4K3 w - - 0 1", "e1") == "d1 d2 f1 f2");
  // When in check, other pieces may only block or capture.
  CHECK(TargetsFrom("4r2k/8/8/8/8/8/8/R3K3 w - - 0 1", "a1").empty());
  CHECK(TargetsFrom("4r2k/8/8/8/8/R7/8/4K3 w - - 0 1", "a3") == "e3");
}

TEST_CASE("A king castles when the path is clear and safe") {
  CHECK(TargetsFrom("r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1", "e1") ==
        "c1 d1 d2 e2 f1 f2 g1");
  CHECK(TargetsFrom("r3k2r/8/8/8/8/8/8/R3K2R b KQkq - 0 1", "e8") ==
        "c8 d7 d8 e7 f7 f8 g8");
  // The rook may pass over an attacked square (b1); only the king may not.
  CHECK(TargetsFrom("1r4k1/8/8/8/8/8/8/R3K2R w KQ - 0 1", "e1") ==
        "c1 d1 d2 e2 f1 f2 g1");
}

TEST_CASE("Castling is refused when a rule forbids it") {
  // The king or rook has already moved.
  CHECK(TargetsFrom("4k3/8/8/8/8/8/8/R3K2R w - - 0 1", "e1") ==
        "d1 d2 e2 f1 f2");
  // The king is in check.
  CHECK(TargetsFrom("4r1k1/8/8/8/8/8/8/R3K2R w KQ - 0 1", "e1") ==
        "d1 d2 f1 f2");
  // The king would pass over an attacked square (f1).
  CHECK(TargetsFrom("5rk1/8/8/8/8/8/8/R3K2R w KQ - 0 1", "e1") ==
        "c1 d1 d2 e2");
  // A piece stands in the way, even another rook of the same side.
  CHECK(TargetsFrom("4k3/8/8/8/8/8/8/RN2K2R w KQ - 0 1", "e1") ==
        "d1 d2 e2 f1 f2 g1");
  CHECK(TargetsFrom("4k3/8/8/8/8/8/8/R3KR1R w KQ - 0 1", "e1") ==
        "c1 d1 d2 e2 f2");
}

TEST_CASE("A pawn can capture en passant") {
  CHECK(TargetsFrom("4k3/8/8/8/3pP3/8/8/4K3 b - e3 0 1", "d4") == "d3 e3");
  CHECK(TargetsFrom("4k3/8/8/8/3pP3/8/8/4K3 b - - 0 1", "d4") == "d3");
  // Capturing would remove both pawns from the rank and expose the king.
  CHECK(TargetsFrom("8/8/8/8/k2Pp2Q/8/8/3K4 b - d3 0 1", "e4") == "e3");
}

TEST_CASE("A pawn reaching the last rank can become four different pieces") {
  CHECK(TargetsFrom("8/P6k/8/8/8/8/8/K7 w - - 0 1", "a7") == "a8 a8 a8 a8");
  CHECK(TargetsFrom("7k/8/8/8/8/8/p7/1N5K b - - 0 1", "a2") ==
        "a1 a1 a1 a1 b1 b1 b1 b1");
}

}  // namespace
}  // namespace chess2d
