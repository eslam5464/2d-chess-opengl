#include "render/board_layout.h"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>
#include <optional>
#include <string>

namespace chess2d {
namespace {

// Returns the name of the square at a point, or "" if it is off the board.
std::string NameAt(const BoardLayout& layout, Point point) {
  const std::optional<Square> square = layout.SquareAt(point);
  return square ? square->Name() : "";
}

TEST_CASE("White at the bottom has a1 in the bottom left corner") {
  const BoardLayout layout({800, 800}, Color::kWhite);

  CHECK(NameAt(layout, {60, 740}) == "a1");
  CHECK(NameAt(layout, {740, 740}) == "h1");
  CHECK(NameAt(layout, {60, 60}) == "a8");
  CHECK(NameAt(layout, {740, 60}) == "h8");
  // Just right of and just above the centre of the window.
  CHECK(NameAt(layout, {410, 390}) == "e5");
}

TEST_CASE("Black at the bottom turns the board around") {
  const BoardLayout layout({800, 800}, Color::kBlack);

  CHECK(NameAt(layout, {60, 740}) == "h8");
  CHECK(NameAt(layout, {740, 60}) == "a1");
  CHECK(NameAt(layout, {410, 390}) == "d4");
}

TEST_CASE("The board stays square and centred when the window is resized") {
  // The 2019 version mapped clicks to the wrong square after a resize.
  const BoardLayout wide({1600, 800}, Color::kWhite);
  CHECK(NameAt(wide, {460, 740}) == "a1");
  CHECK(NameAt(wide, {1140, 60}) == "h8");
  CHECK(NameAt(wide, {810, 390}) == "e5");
  CHECK(NameAt(wide, {300, 400}).empty());
  CHECK(NameAt(wide, {1300, 400}).empty());

  const BoardLayout tall({800, 1600}, Color::kWhite);
  CHECK(NameAt(tall, {60, 1140}) == "a1");
  CHECK(NameAt(tall, {400, 200}).empty());
}

TEST_CASE("Points outside the window are off the board") {
  const BoardLayout layout({800, 800}, Color::kWhite);

  CHECK(NameAt(layout, {-1, 400}).empty());
  CHECK(NameAt(layout, {400, -1}).empty());
  CHECK(NameAt(layout, {801, 400}).empty());
  CHECK(NameAt(layout, {400, 801}).empty());
}

TEST_CASE("Every square is found again at the place where it is drawn") {
  const Size size = GENERATE(Size{800, 800}, Size{1000, 750}, Size{333, 517});
  const Color bottom = GENERATE(Color::kWhite, Color::kBlack);
  CAPTURE(size.width, size.height, bottom == Color::kWhite);
  const BoardLayout layout(size, bottom);
  REQUIRE(layout.square_size() > 0.0F);

  for (int rank = 0; rank < kBoardSize; ++rank) {
    for (int file = 0; file < kBoardSize; ++file) {
      const Square square = *Square::At(file, rank);
      const Point corner = layout.TopLeft(square);
      const float last = layout.square_size() - 1;
      CHECK(layout.SquareAt(corner) == square);
      CHECK(layout.SquareAt({corner.x + last, corner.y + last}) == square);
    }
  }
}

TEST_CASE("A window too small for a board has no squares to click") {
  const Size size = GENERATE(Size{0, 0}, Size{5, 5}, Size{800, 0});
  CAPTURE(size.width, size.height);
  CHECK(NameAt(BoardLayout(size, Color::kWhite), {0, 0}).empty());
}

TEST_CASE("Mouse positions are scaled on high-density screens") {
  const Point point = ToFramebufferPixels({100, 50}, {800, 600}, {1600, 1200});
  CHECK(point.x == 200.0F);
  CHECK(point.y == 100.0F);
}

TEST_CASE("A minimized window does not break mouse positions") {
  const Point point = ToFramebufferPixels({10, 10}, {0, 0}, {0, 0});
  CHECK(point.x == 0.0F);
  CHECK(point.y == 0.0F);
}

}  // namespace
}  // namespace chess2d
