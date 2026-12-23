#include "ai/best_move.h"

#include <algorithm>
#include <atomic>
#include <catch2/catch_test_macros.hpp>
#include <chrono>
#include <set>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

#include "ai/level.h"
#include "tests/core/chess_testing.h"

namespace chess2d {
namespace {

using std::chrono::milliseconds;
using std::chrono::steady_clock;

// Returns the best move as text such as "e2e4".
std::string BestFrom(const Game& game, const SearchLimits& limits) {
  const std::optional<Move> move = BestMove(game, limits);
  return move ? move->from.Name() + move->to.Name() : "none";
}

std::string BestFrom(std::string_view fen, int depth) {
  return BestFrom(Game(PositionFrom(fen)), {.depth = depth});
}

TEST_CASE("There is no best move once the game is over") {
  Game game;
  for (const char* move : {"f2f3", "e7e5", "g2g4", "d8h4"}) {
    REQUIRE(game.Play(MoveFrom(move)));
  }
  CHECK_FALSE(BestMove(game, {.depth = 2}).has_value());
}

TEST_CASE("The computer sees checkmate in one move") {
  // The shortest possible game, before its last move.
  Game game;
  for (const char* move : {"f2f3", "e7e5", "g2g4"}) {
    REQUIRE(game.Play(MoveFrom(move)));
  }
  CHECK(BestFrom(game, {.depth = 2}) == "d8h4");
  // A rook on the last rank, with the king behind its own pawns.
  CHECK(BestFrom("6k1/5ppp/8/8/8/8/8/K2R4 w - - 0 1", 2) == "d1d8");
}

TEST_CASE("The computer sees checkmate in two moves") {
  // A famous problem by Paul Morphy. Only the quiet rook move works.
  CHECK(BestFrom("kbK5/pp6/1P6/8/8/8/8/R7 w - - 0 1", 3) == "a1a6");
}

TEST_CASE("The computer does not lose a queen for a protected pawn") {
  // Looking one move ahead, taking on d5 seems to win a pawn.
  CHECK(BestFrom("4k3/8/4p3/3p4/8/8/8/3QK3 w - - 0 1", 1) != "d1d5");
}

TEST_CASE("A winning computer does not repeat the position") {
  Game game(PositionFrom("8/8/8/3k4/8/8/8/R3K3 w - - 0 1"));
  const SearchLimits limits = {.depth = 1};
  const Move first = *BestMove(game, limits);
  const Move back = {first.to, first.from, std::nullopt};
  const std::vector<Move> round = {first, MoveFrom("d5e5"), back,
                                   MoveFrom("e5d5")};
  for (const Move& move : round) REQUIRE(game.Play(move));

  const std::optional<Move> second = BestMove(game, limits);
  REQUIRE(second.has_value());
  CHECK(*second != first);
}

TEST_CASE("The computer obeys its time limit") {
  const steady_clock::time_point start = steady_clock::now();
  const std::optional<Move> move =
      BestMove(Game(), {.depth = 50, .time = milliseconds(100)});
  CHECK(move.has_value());
  // Generous, because a test computer can be busy.
  CHECK(steady_clock::now() - start < milliseconds(2000));
}

TEST_CASE("The computer stops thinking on request") {
  std::atomic<bool> has_finished = false;
  std::jthread thinking([&has_finished](const std::stop_token& stop) {
    BestMove(Game(), {.depth = 50}, stop);
    has_finished = true;
  });
  std::this_thread::sleep_for(milliseconds(50));
  CHECK_FALSE(has_finished);

  const steady_clock::time_point start = steady_clock::now();
  thinking.request_stop();
  thinking.join();
  CHECK(steady_clock::now() - start < milliseconds(2000));
}

TEST_CASE("Tolerance makes games differ but never gives up a checkmate") {
  std::set<std::string> openings;
  for (std::uint32_t seed = 0; seed < 10; ++seed) {
    const SearchLimits careless = {.depth = 1, .tolerance = 100, .seed = seed};
    openings.insert(BestFrom(Game(), careless));
    const Game winning(PositionFrom("6k1/5ppp/8/8/8/8/8/K2R4 w - - 0 1"));
    CHECK(BestFrom(winning, careless) == "d1d8");
  }
  CHECK(openings.size() > 1);
}

TEST_CASE("Every level finishes a won game") {
  for (const Level level : {Level::kEasy, Level::kMedium, Level::kHard}) {
    const Game game(PositionFrom("6k1/5ppp/8/8/8/8/8/K2R4 w - - 0 1"));
    CHECK(BestFrom(game, LimitsFor(level, 1)) == "d1d8");
  }
}

}  // namespace
}  // namespace chess2d
