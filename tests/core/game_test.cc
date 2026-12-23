#include "core/game.h"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>
#include <initializer_list>
#include <string>
#include <string_view>

#include "tests/core/chess_testing.h"

namespace chess2d {
namespace {

void PlayAll(Game& game, std::initializer_list<std::string_view> moves) {
  for (const std::string_view move : moves) {
    CAPTURE(move);
    REQUIRE(game.GetOutcome() == Outcome::kOngoing);
    REQUIRE(game.Play(MoveFrom(move)));
  }
}

TEST_CASE("Players take turns and illegal moves change nothing") {
  Game game;
  const std::string before = game.position().ToFen();

  CHECK_FALSE(game.Play(MoveFrom("e2e5")));
  CHECK_FALSE(game.Play(MoveFrom("e7e5")));
  CHECK(game.position().ToFen() == before);

  CHECK(game.Play(MoveFrom("e2e4")));
  CHECK(game.position().side_to_move() == Color::kBlack);
}

TEST_CASE("The fastest checkmate ends the game and Black wins") {
  Game game;
  PlayAll(game, {"f2f3", "e7e5", "g2g4", "d8h4"});

  CHECK(game.GetOutcome() == Outcome::kCheckmate);
  CHECK(game.Winner() == Color::kBlack);
  CHECK_FALSE(game.Play(MoveFrom("a2a3")));
}

TEST_CASE("A side that cannot move but is not in check is stalemated") {
  const Game game(PositionFrom("7k/5Q2/6K1/8/8/8/8/8 b - - 0 1"));

  CHECK(game.GetOutcome() == Outcome::kStalemate);
  CHECK(game.Winner() == std::nullopt);
}

TEST_CASE("Undo restores the exact earlier position") {
  Game game;
  CHECK_FALSE(game.Undo());

  PlayAll(game, {"e2e4", "a7a6", "e4e5", "d7d5"});
  const std::string before_capture = game.position().ToFen();
  PlayAll(game, {"e5d6"});  // En passant, which removes a pawn elsewhere.

  CHECK(game.Undo());
  CHECK(game.position().ToFen() == before_capture);
}

TEST_CASE("Undo after checkmate lets the game continue") {
  Game game;
  PlayAll(game, {"f2f3", "e7e5", "g2g4", "d8h4"});

  CHECK(game.Undo());
  CHECK(game.GetOutcome() == Outcome::kOngoing);
  CHECK(game.Play(MoveFrom("a7a6")));
}

TEST_CASE("The same position for the third time is a draw") {
  Game game;
  PlayAll(game, {"g1f3", "g8f6", "f3g1", "f6g8", "g1f3", "g8f6", "f3g1"});
  CHECK(game.GetOutcome() == Outcome::kOngoing);

  PlayAll(game, {"f6g8"});
  CHECK(game.GetOutcome() == Outcome::kThreefoldRepetition);
  CHECK_FALSE(game.Play(MoveFrom("e2e4")));
}

TEST_CASE("Positions with different castling rights are not the same") {
  Game game(PositionFrom("r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1"));
  // The pieces are back on their squares for the third time, but the first
  // time castling was still allowed.
  PlayAll(game,
          {"a1b1", "a8b8", "b1a1", "b8a8", "a1b1", "a8b8", "b1a1", "b8a8"});
  CHECK(game.GetOutcome() == Outcome::kOngoing);

  PlayAll(game, {"a1b1", "a8b8"});
  CHECK(game.GetOutcome() == Outcome::kThreefoldRepetition);
}

TEST_CASE("En passant matters for repetition only if a pawn can capture") {
  Game game;
  // After e2e4 no black pawn can capture on e3, so this position counts.
  PlayAll(game, {"e2e4", "g8f6", "g1f3", "f6g8", "f3g1", "g8f6", "g1f3", "f6g8",
                 "f3g1"});
  CHECK(game.GetOutcome() == Outcome::kThreefoldRepetition);
}

TEST_CASE("Fifty moves each without a capture or pawn move is a draw") {
  Game game(PositionFrom("7k/8/8/8/8/8/R7/K7 w - - 99 80"));
  PlayAll(game, {"a2b2"});
  CHECK(game.GetOutcome() == Outcome::kFiftyMoveRule);
}

TEST_CASE("Checkmate on the last of the fifty moves still wins") {
  Game game(PositionFrom("7k/8/6K1/8/8/8/8/R7 w - - 99 80"));
  PlayAll(game, {"a1a8"});
  CHECK(game.GetOutcome() == Outcome::kCheckmate);
  CHECK(game.Winner() == Color::kWhite);
}

TEST_CASE("The game is drawn when neither side could ever give checkmate") {
  const std::string fen =
      GENERATE(as<std::string>{}, "7k/8/8/8/8/8/8/7K w - - 0 1",
               "7k/8/8/8/8/8/8/2B4K w - - 0 1", "6nk/8/8/8/8/8/8/7K w - - 0 1",
               // Both bishops stand on dark squares.
               "5b1k/8/8/8/8/8/8/2B4K w - - 0 1");
  CAPTURE(fen);
  CHECK(Game(PositionFrom(fen)).GetOutcome() == Outcome::kInsufficientMaterial);
}

TEST_CASE("The game goes on while checkmate is still possible") {
  const std::string fen =
      GENERATE(as<std::string>{}, "7k/8/8/8/8/8/4P3/7K w - - 0 1",
               "7k/8/8/8/8/8/8/R6K w - - 0 1", "7k/8/8/8/8/8/8/1NN4K w - - 0 1",
               // Bishops on squares of different colours.
               "2b4k/8/8/8/8/8/8/2B4K w - - 0 1");
  CAPTURE(fen);
  CHECK(Game(PositionFrom(fen)).GetOutcome() == Outcome::kOngoing);
}

}  // namespace
}  // namespace chess2d
