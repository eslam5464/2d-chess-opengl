# 0015: Show moves without chess notation

- Status: accepted
- Date: 2026-12-24

## Context

The move list used standard notation, such as `fxe5`. It is short, but it leaves
out where the piece came from and uses a letter for the piece. Our first player
found it very confusing.

## Options

1. **Standard notation.** Known to every chess player, unreadable to others.
2. **Words**, such as "pawn takes e5". Clear, but too long for two columns.
3. **A picture of the piece, then both squares**: e2 → e4, or f4 x e5.

## Decision

Option 3. Resting the mouse on a move shows option 2 and the standard notation.
The names match the letters and numbers along the edges of the board, so nothing
has to be learned first.

## Consequences

- `PlayedMove` also stores the piece and what it captured. The captured pieces in
  the panel use the same facts.
- `DescribeMove()` writes the sentence, and `Notation()` stays beside it. Both read
  the facts in `PlayedMove`, so they cannot disagree about a move.
- The font has no arrow, so the panel draws one.
- `AddPiece()` draws the pictures from the same shapes as the board.
- The panel is wider, 320 instead of 250.
