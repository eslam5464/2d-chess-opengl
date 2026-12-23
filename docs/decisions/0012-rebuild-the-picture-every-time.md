# 0012: Rebuild the whole picture every time

- Status: accepted
- Date: 2026-12-23

## Context

When a piece moves or the window changes size, the picture must change. The
triangles on the graphics card can be updated in part or replaced.

## Options

1. **Keep each piece on the graphics card** and only change its position. This is
   what large 3D games do.
2. **Build all triangles again** from the current position for every drawing.

## Decision

Option 2. The picture is always made from the current position, so it can never
show something old. A few thousand triangles are very little work for a graphics
card.

## Consequences

- There is no code to keep the picture and the game in step.
- The game sleeps until something happens, so an idle board costs nothing.
- Constant animation would repeat this work for every frame. That should still be
  fine for one chess board, but it would be the first thing to measure.
