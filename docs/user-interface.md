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

## Choosing an opponent

The game opens with the questions of **New game**: against whom, which side and
which level. The board already shows the pieces, but nothing moves until **Start
game** is pressed. So nobody plays a few moves before finding out who the opponent
is. The usual answers are already chosen, and one click is enough to start.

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

Resting the mouse on a move explains it in words. The sentences come from
`DescribeMove()`:

| What happened | Example |
|---|---|
| A piece moves | White pawn moves from e2 to e4 |
| A piece captures | White bishop takes knight on f3 |
| En passant | White pawn takes pawn on d6. *En passant: it takes a pawn that just passed beside it* |
| Castling | White king castles to g1. *The rook jumps over it to f1* |
| Promotion | White pawn moves from a7 to a8. *It becomes a queen* |
| Check, checkmate | *Check: Black's king is attacked* |

The last line shows the notation, for players who want to learn it. Meanwhile the
board marks both squares of the move in blue. The pieces stay where they are now,
so the past cannot be mistaken for the current game.

[Decision 0015](decisions/0015-move-list-without-notation.md) explains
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

After a click, the piece slides for 0.2 seconds, so the eye can follow it. **Slide
pieces** turns this off for players who dislike movement. The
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

**Show FPS** displays the measured speed at the bottom of the panel. Between moves
it is 0, so the speed of the last move is shown too.

## Starting a game

The game opens against the computer, with the player as White on level Medium, so
one can start at once. **New game** asks who plays, on which side and how well.
Nothing is lost before **Start game** is pressed. The board turns so that the
player's own pieces are at the bottom.

**Undo** against the computer takes back the computer's answer too. Otherwise it
would be the computer's turn, and it would simply move again. While the computer
is thinking, **Undo** stops it and takes back only the player's move.

## The settings

**Settings** replaces the lower part of the side panel until the player presses
**Back to game** or Escape. The board stays visible and the game can go on.

| Finding | What we took |
|---|---|
| [Microsoft](https://learn.microsoft.com/en-us/windows/apps/design/app-settings/guidelines-for-app-settings): apply a change at once, without a confirm button | No "Save" button |
| Microsoft: everyday actions do not belong in settings, and a page should have only four or five | Undo and similar buttons stay with the game; four settings on one page |
| [Material Design](https://m1.material.io/patterns/settings.html): explain a setting in one line below its name | A short grey hint under each one |

Settings last until the game closes. [Ideas](ideas.md) lists what could come
later.

## Window size

The smallest window is 800 by 600, multiplied by the display scaling, but never
larger than the screen.
