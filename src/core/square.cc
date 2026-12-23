#include "core/square.h"

namespace chess2d {

std::optional<Square> Square::FromName(std::string_view name) {
  if (name.size() != 2) return std::nullopt;
  return At(name[0] - 'a', name[1] - '1');
}

std::string Square::Name() const {
  return {static_cast<char>('a' + file()), static_cast<char>('1' + rank())};
}

}  // namespace chess2d
