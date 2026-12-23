# Chess rules

This page explains how the game knows which moves are allowed and when a game is
over. All of it lives in `src/core/` and runs without a window.

## The parts

| Type | Its one job |
|---|---|
| `Square` | One of the 64 squares. It can never be off the board |
| `Piece` | A type and a colour |
| `Move` | From, to, and the piece a pawn becomes |
| `Position` | One moment in a game: pieces, whose turn, castling rights, en passant |
| `LegalMoves()` | Every move the side to move may play |
| `Game` | A whole game: plays moves, takes them back, lists them, knows the result |
| `PlayedMove` | A move and what happened: captured piece, castling, check. Worked out once, when it is played |
| `Notation()` | Write a move the way chess players do |

## How a legal move is found

```mermaid
flowchart LR
    position["Position"] --> pattern["Follow each piece's<br/>movement pattern"]
    pattern --> try["Try each move<br/>on a copy"]
    try --> check{"Own king<br/>in check?"}
    check -- yes --> drop["Drop it"]
    check -- no --> keep["Legal move"]
```

A pinned piece, a king stepping into danger and a check that must be answered
all look like separate rules. They are one rule: **after your move, your own king
may not be in check.** Trying the move and looking covers every case.
[Decision 0008](decisions/0008-try-moves-on-a-copy.md) explains the cost.

To find out whether a king is in check, the code looks outward from the king. If
a knight's jump away there is an enemy knight, that knight gives check. The same
idea works for the other pieces.

## Moves that need more than the board

The board alone does not say whether these are allowed, so `Position` remembers
a few extra facts.

| Move | What must be remembered |
|---|---|
| Castling | Whether the king or that rook has ever moved, or the rook was captured |
| En passant | Which square a pawn just passed over. Forgotten after one move |
| Promotion | Nothing, but one pawn step becomes four moves: queen, rook, bishop, knight |

## How a game ends

| Outcome | When |
|---|---|
| Checkmate | No legal move, and the king is in check |
| Stalemate | No legal move, and the king is not in check |
| Insufficient material | Only kings, plus at most one knight or bishop, or bishops that all stand on one colour |
| Fifty-move rule | Fifty moves by each side without a capture or a pawn move |
| Threefold repetition | The same position for the third time |

> [!NOTE]
> In official games a player must claim the last two draws. Here the game ends
> by itself, because there is no arbiter to claim to.

Two positions count as the same only if the same moves are possible. If castling
was still allowed the first time, that time does not count.

## FEN: a position as text

Forsyth-Edwards Notation is the standard way to write a position on one line.
This is the start of a game:

```text
rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1
```

The parts are the pieces from the top rank down (capitals are White, digits are
empty squares), the side to move, castling rights, the en passant square, and two
move counters. Tests use it to set up any situation in one line.

## Writing moves down

`Game` keeps every move together with its name in standard algebraic notation,
which the side panel shows.

| Written | Meaning |
|---|---|
| `e4` | A pawn moves to e4 |
| `Nf3` | A knight moves to f3 |
| `exd5` | The pawn on the e-file captures on d5 |
| `Nbd2` | The knight from the b-file, because another could go there too |
| `O-O`, `O-O-O` | Castling on the king's side, the queen's side |
| `e8=Q` | A pawn becomes a queen |
| `+`, `#` | Check, checkmate |

The name depends on the position before the move, so it is worked out when the
move is played. A test replays a complete game from 1858 and compares every move
with the published record.

## How we know the rules are right

**Small tests** describe one rule each. Three of them come from bugs in the
[2019 version](review-of-2019-code.md): the rook that jumped over its own pawn,
the knight that could not go from b3 to a1, and the missing double pawn step.

**Perft** ("performance test") checks everything together. It plays every
possible move to a fixed depth and counts the positions. One wrong rule changes
the total, and the correct totals are
[published](https://www.chessprogramming.org/Perft_Results).

| Position | Depth | Published count |
|---|---:|---:|
| Start of the game | 4 | 197,281 |
| "Kiwipete", full of special moves | 3 | 97,862 |
| Endgame with pins and en passant | 4 | 43,238 |
| Promotions and castling | 3 | 9,467 |

Run only these with `./build/linux-debug/bin/core_tests "[perft]"`.
