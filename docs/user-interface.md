# User interface

This page explains what the player sees and why. The goal: someone who has never
read chess notation can follow a game.

## What other chess programs do

| Finding | What we took |
|---|---|
| [Lichess](https://github.com/lichess-org/lila/blob/master/modules/pref/src/main/Pref.scala) shows square names by default and lets the player choose where, or turn them off | Names along the edges, with a switch |
| Lichess and [Chess.com](https://support.chess.com/en/articles/8614003-how-do-i-manage-my-live-chess-settings) can show a picture of the piece instead of a letter | Pictures in the move list |
| The [official rules](https://rcc.fide.com/?p=880) recommend pictures in print, because the letters differ between languages | The same |
| Lichess allows both clicking and dragging by default | Both |
| [Chessground](https://github.com/lichess-org/chessground), the board of Lichess, slides pieces | A short slide |
| [Recognizing is easier than remembering](https://www.nngroup.com/articles/recognition-and-recall/) | Names on the squares where a piece can go |

We found no study of beginners reading chess notation. The simpler move list
rests on the last row and on trying the game.

## Names of the squares

The letters a to h are below the board and the numbers 1 to 8 at its left. They
turn with the board. **Show square names** hides them; the board keeps its size,
so nothing jumps.

While a piece is selected, its square and every square it can go to also show
their full name, such as `e4`. The switch does not change that.

## The move list

| Move | In the list | Chess notation |
|---|---|---|
| A pawn moves | picture, e2 → e4 | `e4` |
| A pawn captures | picture, f4 x e5 | `fxe5` |
| Castling | picture, castles | `O-O` |
| A pawn becomes a queen | picture, a7 → a8, picture of the queen | `a8=Q` |

The notation appears when the mouse rests on a move, for players who want to
learn it. [Decision 0015](decisions/0015-move-list-without-notation.md) explains
the choice.

## Moving a piece

Click a piece and then a square, or drag the piece there. Both go through
`HumanPlayer`:

- Pressing the button on a piece selects it. If another piece was selected and
  can go there, that move is played instead.
- Releasing it on a square where the piece can go plays the move.
- Releasing it anywhere else puts the piece back and keeps it selected.
- Clicking the selected piece again cancels.

A hand is never perfectly still, so a piece only leaves its square after the
mouse has moved a few pixels.

After a click, the piece slides for 0.2 seconds, so the eye can follow it. The
rook slides too when castling, and undo slides back. A piece that was dragged is
already there. The game has changed before the slide begins; `Slide` only affects
the picture.

## Captured pieces

Two rows show what each side has taken. The number tells how many points a side
is ahead, using the usual values: pawn 1, knight and bishop 3, rook 5, queen 9.

## Frames per second

The game draws only when something changes. While a piece is dragged or slides,
**FPS limit** decides how often:

| Choice | Meaning |
|---|---|
| Match screen | As often as the screen can show a new picture. The default |
| Unlimited | As often as possible. Uses the most power and can show parts of two pictures at once |
| 60, 30 | At most this many. Saves power |

**Show FPS** displays the measured speed. Between moves it is 0, so the panel
also shows the speed of the last move.

## Window size

The smallest window is 800 by 600, multiplied by the display scaling, but never
larger than the screen.

Settings last until the game closes. [Ideas](ideas.md) lists what could come
later.
