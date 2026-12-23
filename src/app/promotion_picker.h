#ifndef CHESS2D_APP_PROMOTION_PICKER_H_
#define CHESS2D_APP_PROMOTION_PICKER_H_

#include <optional>

#include "core/piece.h"
#include "render/geometry.h"

namespace chess2d {

// Asks what a pawn of this colour should become, in a small window around
// `center`, which is in window units. Returns the choice once the player has
// made one. Call it between Gui::BeginFrame() and Gui::Render().
std::optional<PieceType> DrawPromotionPicker(Point center, Color color);

}  // namespace chess2d

#endif  // CHESS2D_APP_PROMOTION_PICKER_H_
