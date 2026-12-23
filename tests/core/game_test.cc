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

// Plays the moves and returns their names in chess notation: "e4 e5 Nf3".
std::string NotationOf(Game game,
                       std::initializer_list<std::string_view> moves) {
  PlayAll(game, moves);
  std::string joined;
  for (const PlayedMove& played : game.history()) {
    if (!joined.empty()) joined += ' ';
    joined += played.notation;
  }
  return joined;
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

TEST_CASE("A game remembers its moves by their names") {
  CHECK(NotationOf(Game(), {"e2e4", "e7e5", "g1f3", "b8c6", "f1b5"}) ==
        "e4 e5 Nf3 Nc6 Bb5");

  Game game;
  PlayAll(game, {"e2e4", "e7e5"});
  CHECK(game.history().back().move == MoveFrom("e7e5"));
  CHECK(game.Undo());
  CHECK(game.history().size() == 1);
}

TEST_CASE("A game remembers which piece moved and what it captured") {
  Game game;
  PlayAll(game, {"e2e4", "d7d5", "e4d5"});
  const PlayedMove& quiet = game.history()[1];
  CHECK(quiet.piece == Piece{PieceType::kPawn, Color::kBlack});
  CHECK_FALSE(quiet.captured.has_value());

  const PlayedMove& capture = game.history()[2];
  CHECK(capture.piece == Piece{PieceType::kPawn, Color::kWhite});
  CHECK(capture.captured == Piece{PieceType::kPawn, Color::kBlack});
}

TEST_CASE("En passant is remembered as capturing a pawn") {
  Game game;
  PlayAll(game, {"e2e4", "a7a6", "e4e5", "d7d5", "e5d6"});
  CHECK(game.history().back().captured ==
        Piece{PieceType::kPawn, Color::kBlack});
}

TEST_CASE("Captures are written with an x") {
  CHECK(NotationOf(Game(), {"e2e4", "d7d5", "e4d5", "d8d5"}) ==
        "e4 d5 exd5 Qxd5");
  // En passant captures a pawn that is not on the target square.
  CHECK(NotationOf(Game(), {"e2e4", "a7a6", "e4e5", "d7d5", "e5d6"}) ==
        "e4 a6 e5 d5 exd6");
}

TEST_CASE("Check and checkmate are marked") {
  CHECK(NotationOf(Game(), {"e2e4", "f7f6", "d1h5", "g7g6"}) ==
        "e4 f6 Qh5+ g6");
  CHECK(NotationOf(Game(), {"f2f3", "e7e5", "g2g4", "d8h4"}) ==
        "f3 e5 g4 Qh4#");
}

TEST_CASE("Castling has its own notation") {
  const std::string_view fen = "r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1";
  CHECK(NotationOf(Game(PositionFrom(fen)), {"e1g1", "e8c8"}) == "O-O O-O-O");
  // The rook arrives on d1 and attacks the king on d8.
  CHECK(NotationOf(Game(PositionFrom("3k4/8/8/8/8/8/8/R3K3 w Q - 0 1")),
                   {"e1c1"}) == "O-O-O+");
}

TEST_CASE("Promotion names the new piece") {
  const Position start = PositionFrom("3r3k/4P3/8/8/8/8/8/K7 w - - 0 1");
  CHECK(NotationOf(Game(start), {"e7e8r"}) == "e8=R+");
  CHECK(NotationOf(Game(start), {"e7d8n"}) == "exd8=N");
}

TEST_CASE("The starting square is added when two pieces could make the move") {
  // By file, by rank, and by both when neither is enough.
  CHECK(NotationOf(Game(PositionFrom("3r3r/1k6/8/8/8/8/8/6K1 b - - 0 1")),
                   {"d8f8"}) == "Rdf8");
  CHECK(NotationOf(Game(PositionFrom("7k/8/8/R7/8/8/8/R5K1 w - - 0 1")),
                   {"a1a3"}) == "R1a3");
  CHECK(NotationOf(Game(PositionFrom("1k6/8/8/8/4Q2Q/8/K7/7Q w - - 0 1")),
                   {"h4e1"}) == "Qh4e1");
  // The knight on e3 is pinned, so only the other one can go to c4.
  CHECK(NotationOf(Game(PositionFrom("k3r3/8/8/8/8/4N3/3N4/4K3 w - - 0 1")),
                   {"d2c4"}) == "Nc4");
}

TEST_CASE("A famous game reads as it does in chess books") {
  // Paul Morphy's "Opera Game", Paris 1858.
  CHECK(NotationOf(Game(),
                   {"e2e4", "e7e5", "g1f3", "d7d6", "d2d4", "c8g4", "d4e5",
                    "g4f3", "d1f3", "d6e5", "f1c4", "g8f6", "f3b3", "d8e7",
                    "b1c3", "c7c6", "c1g5", "b7b5", "c3b5", "c6b5", "c4b5",
                    "b8d7", "e1c1", "a8d8", "d1d7", "d8d7", "h1d1", "e7e6",
                    "b5d7", "f6d7", "b3b8", "d7b8", "d1d8"}) ==
        "e4 e5 Nf3 d6 d4 Bg4 dxe5 Bxf3 Qxf3 dxe5 Bc4 Nf6 Qb3 Qe7 Nc3 c6 Bg5 "
        "b5 Nxb5 cxb5 Bxb5+ Nbd7 O-O-O Rd8 Rxd7 Rxd7 Rd1 Qe6 Bxd7+ Nxd7 Qb8+ "
        "Nxb8 Rd8#");
}

}  // namespace
}  // namespace chess2d
