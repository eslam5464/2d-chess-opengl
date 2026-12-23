# Computer player

This page explains how the computer chooses a move. The code is in `src/ai/` and
runs without a window.

## The idea

The computer asks one question again and again: "If I play this, what is the best
my opponent can do?" It answers by trying every move, every reply, every reply to
that, and so on. When it has looked far enough ahead, it guesses who is better.
Then it picks the move whose worst outcome is the least bad. This is called
**minimax**.

```mermaid
flowchart TD
    now["My move"] --> a["Take a pawn"]
    now --> b["Move a knight"]
    a --> a1["Opponent takes<br/>my queen: -8"]
    a --> a2["Opponent does<br/>nothing: +1"]
    b --> b1["Any reply: 0"]
```

Taking the pawn looks better, but the opponent will choose -8. So the knight move
is best.

## The parts

| Part | Its one job |
|---|---|
| `BestMove()` | Search for the best move |
| `Evaluate()` | Guess who is better, without looking ahead |
| `LimitsFor()` | Say how much effort each level makes |
| `ComputerPlayer` | Run the search on a second thread |

The search has no rules of its own. It gets its moves from `LegalMoves()`, like
the mouse does, so the computer cannot cheat.

## Looking further in the same time

About 30 moves are possible at each turn, so each extra move ahead takes up to 30
times longer. Four ideas make that bearable:

- **Alpha-beta: skip what cannot matter.** Once one reply shows that a move is
  worse than another we already have, the other replies are not needed. The
  result is exactly the same.
- **Try promising moves first**, such as a pawn taking a queen. Good moves early
  let alpha-beta skip more.
- **Look one move ahead, then two, then three.** There is always an answer when
  the time is over, and each round tells the next which move to try first.
- **Never stop in the middle of an exchange.** Stopping right after "queen takes
  pawn" would miss "pawn takes queen". So at the end the computer still follows
  captures. This is called quiescence search.

## Guessing who is better

`Evaluate()` counts in hundredths of a pawn: pawn 100, knight 320, bishop 330,
rook 500, queen 900. It adds small bonuses that every beginner's book teaches:
knights and bishops near the middle, pawns that advance, and a king that hides in
a corner until few pieces are left.

## The levels

| Level | Looks ahead | May play a move that is worse by |
|---|---|---|
| Easy | 1 move, then captures | 1.5 pawns |
| Medium | 3 moves, then captures | 0.3 pawns |
| Hard | As far as 2 seconds allow, usually 5 to 6 moves | 0.1 pawns |

"Moves" counts both sides. The last column makes games differ from each other and
Easy careless. A forced checkmate is never given up for variety.

Measured on the development laptop: Easy won 20 of 20 games against random moves,
Medium won 10 of 10 against Easy, and a hurried Hard (4 moves, 0.3 seconds) won 6
of 6 against Medium. These are few games, so they show the order of the levels,
not an exact strength.

## Thinking without freezing the window

Hard thinks for two seconds. In the main loop that would freeze the window, so
`ComputerPlayer` searches on a second thread.

```mermaid
sequenceDiagram
    participant App
    participant Thread as Second thread
    App->>Thread: AskComputer() sends a copy of the game
    Note over App: Sleeps, still reacts to clicks
    Thread->>App: Move is ready, wake up
    App->>App: AskComputer(), then Play()
```

Two threads that change the same data at the same time cause errors that are hard
to find. Three rules prevent them:

- The thread works on its own **copy** of the game.
- Only the finished move is shared, through a **future**: a box that the second
  thread fills once and the main thread looks into. C++ makes that safe.
- `Stop()` asks the thread to stop and **waits until it has**. So after an undo,
  no late answer to an old question can arrive.

## How we know it is right

The tests go through `BestMove()` and use known answers: the shortest possible
game, a back-rank checkmate, and a famous checkmate in two by Paul Morphy. Others
check that it does not lose a queen for a protected pawn, does not go round in
circles when winning, and stops on time or on request. `Match` has its own tests
for turns and undo.

The threads were also run under ThreadSanitizer, a tool that reports unsafe
sharing, and it found nothing.
