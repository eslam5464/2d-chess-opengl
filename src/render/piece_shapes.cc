#include "render/piece_shapes.h"

#include <array>

namespace chess2d {
namespace {

constexpr float kThird = 1.0F / 3.0F;

// Shared by several pieces: the wide foot, and the column that stands on it.
constexpr Box kBase = {0.0F, 0.0F, 1.0F, 0.2F};
constexpr Box kColumn = {kThird, 0.2F, kThird, 0.6F};

constexpr std::array<Box, 4> kPawnBoxes = {{
    kBase,
    kColumn,
    {0.1F, 0.8F, 0.8F, 0.133F},   // Head
    {0.4F, 0.933F, 0.2F, 0.067F}  // Knob on top
}};
constexpr std::array<Corner, 4> kPawnCorners = {{
    {0.66F, 0.2F, 0.231F, 0.125F},    // Foot, right
    {kThird, 0.2F, -0.231F, 0.125F},  // Foot, left
    {0.66F, 0.8F, 0.115F, -0.25F},    // Below the head, right
    {kThird, 0.8F, -0.115F, -0.25F}   // Below the head, left
}};

constexpr std::array<Box, 7> kRookBoxes = {{
    kBase,
    kColumn,
    {0.1F, 0.8F, 0.2F, 0.2F},    // Left tooth
    {0.3F, 0.8F, 0.11F, 0.15F},  // Gap
    {0.4F, 0.8F, 0.2F, 0.2F},    // Middle tooth
    {0.6F, 0.8F, 0.1F, 0.15F},   // Gap
    {0.7F, 0.8F, 0.2F, 0.2F}     // Right tooth
}};
constexpr std::array<Corner, 2> kRookCorners = {{
    {0.66F, 0.2F, 0.231F, 0.125F},   // Foot, right
    {kThird, 0.2F, -0.231F, 0.125F}  // Foot, left
}};

constexpr std::array<Box, 4> kKnightBoxes = {{
    kBase,
    {kThird, 0.2F, kThird, 0.2F},     // Lower neck
    {kThird, 0.6F, kThird, 0.2F},     // Head
    {2 * kThird, 0.5F, kThird, 0.3F}  // Back of the head
}};
constexpr std::array<Corner, 7> kKnightCorners = {{
    {0.833F, 0.2F, -0.667F, 0.6F},      // Neck
    {2 * kThird, 0.4F, -kThird, 0.2F},  // Throat
    {2 * kThird, 0.5F, kThird, -0.1F},  // Below the back of the head
    {0.833F, 0.8F, -0.5F, 0.2F},        // Ear
    {kThird, 0.6F, -0.167F, 0.2F},      // Nose
    {0.66F, 0.2F, 0.038F, 0.167F},      // Foot, right
    {kThird, 0.2F, -0.154F, 0.167F}     // Foot, left
}};

constexpr std::array<Box, 2> kBishopBoxes = {{kBase, kColumn}};
constexpr std::array<Corner, 6> kBishopCorners = {{
    {0.66F, 0.2F, 0.154F, 0.25F},       // Foot, right
    {kThird, 0.2F, -0.154F, 0.25F},     // Foot, left
    {0.5F, 0.8F, 0.167F, 0.2F},         // Point, right half
    {0.5F, 0.8F, -0.167F, 0.2F},        // Point, left half
    {2 * kThird, 0.8F, 0.143F, -0.2F},  // Below the point, right
    {kThird, 0.8F, -0.143F, -0.2F}      // Below the point, left
}};

constexpr std::array<Box, 4> kQueenBoxes = {{
    kBase,
    kColumn,
    {0.1F, 0.8F, 0.8F, 0.033F},  // Brim
    {0.45F, 0.833F, 0.1F, 0.1F}  // Stem of the crown
}};
constexpr std::array<Corner, 12> kQueenCorners = {{
    {0.66F, 0.2F, 0.154F, 0.167F},    // Foot, right
    {kThird, 0.2F, -0.154F, 0.167F},  // Foot, left
    {0.66F, 0.8F, 0.2F, -0.067F},     // Below the brim, right
    {kThird, 0.8F, -0.2F, -0.067F},   // Below the brim, left
    {0.55F, 0.833F, 0.1F, 0.033F},    // Beside the stem, right
    {0.45F, 0.833F, -0.1F, 0.033F},   // Beside the stem, left
    {0.5F, 0.933F, 0.1F, 0.067F},     // Centre point, right half
    {0.5F, 0.933F, -0.1F, 0.067F},    // Centre point, left half
    {0.25F, 0.833F, 0.05F, 0.067F},   // Left point, right half
    {0.25F, 0.833F, -0.05F, 0.067F},  // Left point, left half
    {0.75F, 0.833F, 0.05F, 0.067F},   // Right point, right half
    {0.75F, 0.833F, -0.05F, 0.067F}   // Right point, left half
}};

constexpr std::array<Box, 5> kKingBoxes = {{
    kBase,
    kColumn,
    {0.1F, 0.8F, 0.8F, 0.033F},     // Brim
    {0.45F, 0.833F, 0.1F, 0.167F},  // Upright of the cross
    {0.3F, 0.9F, 0.4F, 0.033F}      // Arms of the cross
}};
constexpr std::array<Corner, 8> kKingCorners = {{
    {0.66F, 0.2F, 0.154F, 0.167F},    // Foot, right
    {kThird, 0.2F, -0.154F, 0.167F},  // Foot, left
    {0.66F, 0.8F, 0.2F, -0.067F},     // Below the brim, right
    {kThird, 0.8F, -0.2F, -0.067F},   // Below the brim, left
    {0.55F, 0.833F, 0.1F, 0.033F},    // Beside the cross, right
    {0.45F, 0.833F, -0.1F, 0.033F},   // Beside the cross, left
    {0.55F, 0.933F, 0.1F, 0.033F},    // Above the arms, right
    {0.45F, 0.933F, -0.1F, 0.033F}    // Above the arms, left
}};

}  // namespace

PieceShape ShapeOf(PieceType type) {
  switch (type) {
    case PieceType::kPawn:
      return {kPawnBoxes, kPawnCorners};
    case PieceType::kKnight:
      return {kKnightBoxes, kKnightCorners};
    case PieceType::kBishop:
      return {kBishopBoxes, kBishopCorners};
    case PieceType::kRook:
      return {kRookBoxes, kRookCorners};
    case PieceType::kQueen:
      return {kQueenBoxes, kQueenCorners};
    case PieceType::kKing:
      return {kKingBoxes, kKingCorners};
  }
  return {};
}

}  // namespace chess2d
