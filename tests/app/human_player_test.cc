#include "app/human_player.h"

#include <catch2/catch_test_macros.hpp>
#include <optional>
#include <string_view>

#include "tests/core/chess_testing.h"

namespace chess2d {
namespace {

Square At(std::string_view name) { return *Square::FromName(name); }

// Presses and releases the button on the same square.
std::optional<Move> Click(HumanPlayer& player, const Position& position,
                          std::string_view square) {
  const std::optional<Move> move = player.Press(position, At(square));
  if (move) return move;
  return player.Release(position, At(square));
}

// Presses on one square and releases on another.
std::optional<Move> Drag(HumanPlayer& player, const Position& position,
                         std::string_view from, std::string_view to) {
  CHECK_FALSE(player.Press(position, At(from)).has_value());
  return player.Release(position, At(to));
}

TEST_CASE("Two clicks make a move") {
  HumanPlayer player;
  const Position start = Position::Start();
  CHECK_FALSE(Click(player, start, "e2").has_value());
  CHECK(player.selected() == At("e2"));
  CHECK(Click(player, start, "e4") == MoveFrom("e2e4"));
  CHECK_FALSE(player.selected().has_value());
}

TEST_CASE("Dragging a piece makes a move") {
  HumanPlayer player;
  CHECK(Drag(player, Position::Start(), "g1", "f3") == MoveFrom("g1f3"));
  CHECK_FALSE(player.is_holding());
}

TEST_CASE("A piece dropped in the wrong place stays selected") {
  HumanPlayer player;
  const Position start = Position::Start();
  CHECK_FALSE(Drag(player, start, "g1", "g5").has_value());
  CHECK(player.selected() == At("g1"));

  // Beside the board.
  player.Press(start, At("g1"));
  CHECK_FALSE(player.Release(start, std::nullopt).has_value());
  CHECK(player.selected() == At("g1"));

  CHECK(Click(player, start, "h3") == MoveFrom("g1h3"));
}

TEST_CASE("Clicking the selected piece again or an empty square cancels") {
  HumanPlayer player;
  const Position start = Position::Start();
  Click(player, start, "e2");
  Click(player, start, "e2");
  CHECK_FALSE(player.selected().has_value());

  Click(player, start, "e2");
  Click(player, start, "e6");
  CHECK_FALSE(player.selected().has_value());
}

TEST_CASE("A selected piece can still be dragged") {
  HumanPlayer player;
  Click(player, Position::Start(), "e2");
  CHECK(Drag(player, Position::Start(), "e2", "e3") == MoveFrom("e2e3"));
}

TEST_CASE("Only the side to move can be selected") {
  HumanPlayer player;
  Click(player, Position::Start(), "e7");
  CHECK_FALSE(player.selected().has_value());
  // Another piece of the same side takes over the selection.
  Click(player, Position::Start(), "e2");
  Click(player, Position::Start(), "d2");
  CHECK(player.selected() == At("d2"));
}

TEST_CASE("A pawn on the last rank waits for the choice of a piece") {
  const Position position = PositionFrom("7k/P7/8/8/8/8/8/7K w - - 0 1");
  HumanPlayer player;
  CHECK_FALSE(Drag(player, position, "a7", "a8").has_value());
  CHECK(player.is_choosing_promotion());
  CHECK(player.ChoosePromotion(PieceType::kKnight) == MoveFrom("a7a8n"));
  CHECK_FALSE(player.is_choosing_promotion());

  Click(player, position, "a7");
  CHECK_FALSE(Click(player, position, "a8").has_value());
  CHECK(player.is_choosing_promotion());
  // Clicking somewhere else cancels.
  Click(player, position, "d4");
  CHECK_FALSE(player.is_choosing_promotion());
}

}  // namespace
}  // namespace chess2d
