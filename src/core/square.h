#ifndef CHESS2D_CORE_SQUARE_H_
#define CHESS2D_CORE_SQUARE_H_

#include <optional>
#include <string>
#include <string_view>

namespace chess2d {

inline constexpr int kBoardSize = 8;
inline constexpr int kSquareCount = kBoardSize * kBoardSize;

// One of the 64 squares. Every Square is on the board: code that might step
// off the edge gets an empty optional instead, so it cannot wrap around to the
// other side or read outside the board.
class Square {
 public:
  // Returns the square at the given file (0 = a) and rank (0 = first rank), or
  // nothing if that is off the board.
  static constexpr std::optional<Square> At(int file, int rank) {
    if (file < 0 || file >= kBoardSize || rank < 0 || rank >= kBoardSize) {
      return std::nullopt;
    }
    return Square(rank * kBoardSize + file);
  }

  // Reads a name such as "e4". Returns nothing if it is not a square.
  static std::optional<Square> FromName(std::string_view name);

  constexpr int file() const { return index_ % kBoardSize; }
  constexpr int rank() const { return index_ / kBoardSize; }

  // Reports whether the square is a dark one, as a1 is.
  constexpr bool is_dark() const { return (file() + rank()) % 2 == 0; }

  // Position in an array of 64 squares: a1 = 0, b1 = 1, h8 = 63.
  constexpr int index() const { return index_; }

  // Returns the square this many steps away, or nothing if it is off the board.
  constexpr std::optional<Square> Offset(int files, int ranks) const {
    return At(file() + files, rank() + ranks);
  }

  std::string Name() const;

  bool operator==(const Square&) const = default;

 private:
  explicit constexpr Square(int index) : index_(index) {}

  int index_;
};

}  // namespace chess2d

#endif  // CHESS2D_CORE_SQUARE_H_
