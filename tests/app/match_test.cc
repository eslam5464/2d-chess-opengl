#include "app/match.h"

#include <catch2/catch_test_macros.hpp>
#include <chrono>
#include <optional>
#include <thread>

#include "tests/core/chess_testing.h"

namespace chess2d {
namespace {

constexpr GameSetup kTwoPeople = {.computer = std::nullopt};
constexpr GameSetup kPlayerIsWhite = {.computer = Color::kBlack,
                                      .level = Level::kEasy};
constexpr GameSetup kPlayerIsBlack = {.computer = Color::kWhite,
                                      .level = Level::kEasy};

// Starts matches whose computer tells nobody when it is ready.
class TestMatch : public Match {
 public:
  explicit TestMatch(const GameSetup& setup) : Match([] {}) { Start(setup); }
};

// Waits for the computer's move and plays it.
void LetComputerMove(Match& match) {
  const auto deadline =
      std::chrono::steady_clock::now() + std::chrono::seconds(10);
  std::optional<Move> move;
  while (!move && std::chrono::steady_clock::now() < deadline) {
    move = match.AskComputer();
    std::this_thread::sleep_for(std::chrono::milliseconds(1));
  }
  REQUIRE(move.has_value());
  REQUIRE(match.Play(*move));
}

TEST_CASE("Nobody can move before a game is started") {
  Match match([] {});
  CHECK_FALSE(match.setup().has_value());
  CHECK(match.WhoseTurn() == Turn::kNobody);
  CHECK_FALSE(match.Play(MoveFrom("e2e4")));
  CHECK_FALSE(match.CanUndo());
  CHECK(match.game().history().empty());

  match.Start(kTwoPeople);
  CHECK(match.WhoseTurn() == Turn::kHuman);
  CHECK(match.Play(MoveFrom("e2e4")));
}

TEST_CASE("The computer answers the player") {
  TestMatch match(kPlayerIsWhite);
  CHECK(match.WhoseTurn() == Turn::kHuman);
  CHECK_FALSE(match.AskComputer().has_value());

  REQUIRE(match.Play(MoveFrom("e2e4")));
  CHECK(match.WhoseTurn() == Turn::kComputer);
  LetComputerMove(match);
  CHECK(match.game().history().size() == 2);
  CHECK(match.WhoseTurn() == Turn::kHuman);
}

TEST_CASE("The computer never moves when two people play") {
  TestMatch match(kTwoPeople);
  REQUIRE(match.Play(MoveFrom("e2e4")));
  CHECK(match.WhoseTurn() == Turn::kHuman);
  CHECK_FALSE(match.AskComputer().has_value());
}

TEST_CASE("Undo takes back one move when two people play") {
  TestMatch match(kTwoPeople);
  REQUIRE(match.Play(MoveFrom("e2e4")));
  REQUIRE(match.Play(MoveFrom("e7e5")));
  CHECK(match.Undo().size() == 1);
  CHECK(match.game().history().size() == 1);
}

TEST_CASE("Undo also takes back the computer's answer") {
  TestMatch match(kPlayerIsWhite);
  REQUIRE(match.Play(MoveFrom("e2e4")));
  LetComputerMove(match);

  const std::vector<PlayedMove> undone = match.Undo();
  REQUIRE(undone.size() == 2);
  // The newest first.
  CHECK(undone[1].move == MoveFrom("e2e4"));
  CHECK(match.game().history().empty());
  CHECK(match.WhoseTurn() == Turn::kHuman);
}

TEST_CASE("Undo while the computer thinks takes back only the player's move") {
  TestMatch match({.computer = Color::kBlack, .level = Level::kHard});
  REQUIRE(match.Play(MoveFrom("e2e4")));
  CHECK_FALSE(match.AskComputer().has_value());

  CHECK(match.Undo().size() == 1);
  CHECK(match.game().history().empty());
  CHECK_FALSE(match.AskComputer().has_value());
}

TEST_CASE("The computer's opening move cannot be taken back") {
  TestMatch match(kPlayerIsBlack);
  LetComputerMove(match);
  CHECK_FALSE(match.CanUndo());
  CHECK(match.Undo().empty());

  REQUIRE(match.Play(MoveFrom("e7e5")));
  CHECK(match.CanUndo());
  CHECK(match.Undo().size() == 1);
  CHECK(match.game().history().size() == 1);
}

TEST_CASE("Nobody has the turn after checkmate") {
  // The shortest possible game. The moves for the computer are played here, so
  // that it surely loses this way.
  TestMatch match(kPlayerIsBlack);
  for (const char* move : {"f2f3", "e7e5", "g2g4", "d8h4"}) {
    REQUIRE(match.Play(MoveFrom(move)));
  }
  CHECK(match.WhoseTurn() == Turn::kNobody);
  CHECK_FALSE(match.AskComputer().has_value());

  // The player can still take back the winning move and try another.
  CHECK(match.Undo().size() == 1);
  CHECK(match.WhoseTurn() == Turn::kHuman);
}

}  // namespace
}  // namespace chess2d
