# 0008: Find legal moves by trying them on a copy

- Status: accepted
- Date: 2026-12-23

## Context

A move is illegal if it leaves your own king in check. The code needs a way to
know that, a way to store the board, and a way to undo.

## Options

1. **Work out legal moves directly**, by first finding pins and checks. Fast, but
   it has many special cases. One en passant capture can uncover a check along a
   rank even though neither pawn was pinned.
2. **Change the board, look, and change it back.** Fast, but undoing a castling,
   promotion or en passant capture exactly is a classic source of bugs.
3. **Copy the position, play the move on the copy, and look.**

The board can be an array of 64 squares, or "bitboards", which pack each kind of
piece into one 64-bit number. Bitboards are much faster and much harder to read.

## Decision

Option 3 with an array of 64 squares. A position is a small value, so copying is
cheap, and the original can never be left half changed.

## Consequences

- Pins, checks and king moves need no code of their own.
- `Game` keeps a list of positions, so undo only removes the last one.
- It is slower than a serious chess engine. A release build counts about four
  million positions per second on the development laptop, which should be plenty
  for a casual opponent. Storing a piece in two bytes instead of eight later made
  this about twice as fast.
- If the computer player turns out too slow, only `src/core/` has to change.
