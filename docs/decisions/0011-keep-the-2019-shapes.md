# 0011: Keep the 2019 piece shapes, stored as data

- Status: accepted
- Date: 2026-12-23

## Context

The original pieces were built by hand from rectangles and triangles. They give
the project its look, but each was a function full of drawing calls.

## Options

1. **Images or a chess font.** Prettier, but they need extra files, a licence and
   code to load them, and nothing of the original would remain.
2. **Keep one drawing function per piece.**
3. **Keep the shapes, but as tables of numbers.**

## Decision

Option 3. The tables contain the original measurements. One function can now draw
any piece in any colour and size, and outlines work for all of them at once.

## Consequences

- The download has no image files that could go missing.
- Changing a piece means editing numbers in `src/render/piece_shapes.cc`.
- Pieces are drawn in their true proportions. In 2019 they were flattened,
  because squares were 100 by 75 pixels.
- Pawns looked too much like rooks. They are drawn smaller than in 2019, and since
  2026-12-24 they have a round head. The other pieces are unchanged.
