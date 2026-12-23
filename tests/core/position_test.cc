#include "core/position.h"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>
#include <optional>
#include <string>

#include "tests/core/chess_testing.h"

namespace chess2d {
namespace {

TEST_CASE("The start position has the standard setup") {
  const Position start = Position::Start();

  CHECK(start.ToFen() ==
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
  CHECK(start.side_to_move() == Color::kWhite);
  CHECK(start.PieceAt(*Square::FromName("a1")) ==
        Piece{PieceType::kRook, Color::kWhite});
  CHECK(start.PieceAt(*Square::FromName("d8")) ==
        Piece{PieceType::kQueen, Color::kBlack});
  CHECK(start.PieceAt(*Square::FromName("e4")) == std::nullopt);
}

TEST_CASE("A position survives being written to FEN and read back") {
  const std::string fen =
      GENERATE(as<std::string>{},
               "rnbqkbnr/pp1ppppp/8/2p5/4P3/8/PPPP1PPP/RNBQKBNR w KQkq c6 0 2",
               "r3k2r/8/8/8/8/8/8/R3K2R b Kq - 12 34",
               "8/8/8/4k3/8/8/8/4K3 w - - 99 80");
  CAPTURE(fen);

  const std::optional<Position> position = Position::FromFen(fen);

  REQUIRE(position.has_value());
  CHECK(position->ToFen() == fen);
}

TEST_CASE("Impossible or malformed FEN is rejected") {
  const std::string fen = GENERATE(
      as<std::string>{}, "", "not a position",
      // Seven ranks, nine files, and an unknown piece letter.
      "4k3/8/8/8/8/8/4K3 w - - 0 1", "4k4/8/8/8/8/8/8/4K3 w - - 0 1",
      "4k3/8/8/8/8/8/8/4K2X w - - 0 1",
      // No black king, and two white kings.
      "8/8/8/8/8/8/8/4K3 w - - 0 1", "4k3/8/8/8/8/8/8/3KK3 w - - 0 1",
      // A pawn on the last rank.
      "P3k3/8/8/8/8/8/8/4K3 w - - 0 1",
      // Castling allowed although the rook is missing.
      "4k3/8/8/8/8/8/8/4K3 w K - 0 1",
      // En passant without a pawn that just moved.
      "4k3/8/8/8/8/8/8/4K3 w - e6 0 1",
      // Bad side to move, bad counters, and a missing field.
      "4k3/8/8/8/8/8/8/4K3 x - - 0 1", "4k3/8/8/8/8/8/8/4K3 w - - -1 1",
      "4k3/8/8/8/8/8/8/4K3 w - - 0 0", "4k3/8/8/8/8/8/8/4K3 w - - 0");
  CAPTURE(fen);

  CHECK_FALSE(Position::FromFen(fen).has_value());
}

// Plays one move and returns the FEN of the result.
std::string FenAfter(std::string_view fen, std::string_view move) {
  return PositionFrom(fen).After(MoveFrom(move)).ToFen();
}

TEST_CASE("Castling also moves the rook and uses up the castling rights") {
  const std::string_view fen = "r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1";
  CHECK(FenAfter(fen, "e1g1") == "r3k2r/8/8/8/8/8/8/R4RK1 b kq - 1 1");
  CHECK(FenAfter(fen, "e1c1") == "r3k2r/8/8/8/8/8/8/2KR3R b kq - 1 1");
}

TEST_CASE("A castling right is lost when that rook moves or is captured") {
  const std::string_view fen = "r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1";
  CHECK(FenAfter(fen, "h1g1") == "r3k2r/8/8/8/8/8/8/R3K1R1 b Qkq - 1 1");
  CHECK(FenAfter(fen, "h1h8") == "r3k2R/8/8/8/8/8/8/R3K3 b Qq - 0 1");
}

TEST_CASE("En passant is possible only right after a double step") {
  CHECK(FenAfter("4k3/8/8/8/3p4/8/4P3/4K3 w - - 0 1", "e2e4") ==
        "4k3/8/8/8/3pP3/8/8/4K3 b - e3 0 1");
  CHECK(FenAfter("4k3/8/8/8/3pP3/8/8/4K3 b - e3 0 1", "d4e3") ==
        "4k3/8/8/8/8/4p3/8/4K3 w - - 0 2");
  CHECK(FenAfter("4k3/8/8/8/3pP3/8/8/4K3 b - e3 0 1", "e8d8") ==
        "3k4/8/8/8/3pP3/8/8/4K3 w - - 1 2");
}

TEST_CASE("A promoted pawn is replaced by the chosen piece") {
  const std::string_view fen = "8/P6k/8/8/8/8/8/K7 w - - 0 1";
  CHECK(FenAfter(fen, "a7a8q") == "Q7/7k/8/8/8/8/8/K7 b - - 0 1");
  CHECK(FenAfter(fen, "a7a8n") == "N7/7k/8/8/8/8/8/K7 b - - 0 1");
}

}  // namespace
}  // namespace chess2d
