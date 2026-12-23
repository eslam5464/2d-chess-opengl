# 0009: Do not give each kind of piece its own class

- Status: accepted
- Date: 2026-12-23

## Context

Chess is a common example for teaching inheritance: a `Piece` base class with
`Pawn`, `Knight` and `King` below it, each with its own `Moves()` function.

## Options

1. **One subclass per kind of piece.**
2. **A small `Piece` value** with a type and a colour, and one module that knows
   how all pieces move.

## Decision

Option 2. The interesting rules do not belong to one piece. Castling involves a
king, a rook, the squares between them and what happened earlier. Check involves
the whole board. With subclasses these rules would be spread over several
classes, and each piece would need access to the full position anyway.

## Consequences

- All movement rules are in one file, `src/core/move_generation.cc`.
- A piece is a plain value, so copying a position is simple and needs no memory
  management.
- Adding a new kind of piece means editing that file. Subclasses would be better
  if pieces were added often, but chess has had the same six for centuries.
- Inheritance is still useful elsewhere: a human and a computer player are truly
  interchangeable, so they will share an interface.
