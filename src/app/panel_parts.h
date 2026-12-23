#ifndef CHESS2D_APP_PANEL_PARTS_H_
#define CHESS2D_APP_PANEL_PARTS_H_

namespace chess2d {

// Parts that the views of the side panel share. Call them while the panel is
// being drawn.

// Draws a button that leaves the view. Returns true when it is pressed, or the
// Escape key instead.
bool DrawBackButton();

void DrawHeading(const char* text);

// Explains the item above it. The gap above is small and the one below large,
// to show which item it belongs to.
void DrawHint(const char* text);

}  // namespace chess2d

#endif  // CHESS2D_APP_PANEL_PARTS_H_
