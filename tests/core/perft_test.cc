#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>
#include <cstdint>
#include <string>
#include <vector>

#include "core/move_generation.h"
#include "tests/core/chess_testing.h"

namespace chess2d {
namespace {

// Counts the positions reachable in exactly `depth` moves. This is known as
// perft. One wrong rule anywhere changes the total.
std::int64_t CountPositions(const Position& position, int depth) {
  const std::vector<Move> moves = LegalMoves(position);
  if (depth == 1) return static_cast<std::int64_t>(moves.size());

  std::int64_t total = 0;
  for (const Move& move : moves) {
    total += CountPositions(position.After(move), depth - 1);
  }
  return total;
}

struct PublishedCount {
  std::string fen;
  int depth;
  std::int64_t positions;
};

// Source: https://www.chessprogramming.org/Perft_Results
TEST_CASE("Position counts match the published results", "[perft]") {
  const PublishedCount expected = GENERATE(values<PublishedCount>({
      {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1", 1, 20},
      {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1", 4, 197281},
      // "Kiwipete": castling, pins, en passant and promotion together.
      {"r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1",
       3, 97862},
      {"8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1", 4, 43238},
      {"r3k2r/Pppp1ppp/1b3nbN/nP6/BBP1P3/q4N2/Pp1P2PP/R2Q1RK1 w kq - 0 1", 3,
       9467},
      // The same position with the colours swapped must give the same count.
      {"r2q1rk1/pP1p2pp/Q4n2/bbp1p3/Np6/1B3NBn/pPPP1PPP/R3K2R b KQ - 0 1", 3,
       9467},
      {"rnbq1k1r/pp1Pbppp/2p5/8/2B5/8/PPP1NnPP/RNBQK2R w KQ - 1 8", 3, 62379},
      {"r4rk1/1pp1qppp/p1np1n2/2b1p1B1/2B1P1b1/P1NP1N2/1PP1QPPP/R4RK1 w - - 0 "
       "10",
       3, 89890},
  }));
  CAPTURE(expected.fen, expected.depth);

  CHECK(CountPositions(PositionFrom(expected.fen), expected.depth) ==
        expected.positions);
}

}  // namespace
}  // namespace chess2d
