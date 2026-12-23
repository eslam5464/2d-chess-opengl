# 0017: No common interface for players

- Status: accepted
- Date: 2026-12-24

## Context

There are now two kinds of player: `HumanPlayer` and `ComputerPlayer`. A `Player`
base class with one class for each was planned for this moment.

## Options

1. **A `Player` base class** with one function that returns the next move.
2. **Two separate classes**, and one place in `App` that knows whose turn it is.

## Decision

Option 2. The two have nothing in common except that a move comes out:

| | `HumanPlayer` | `ComputerPlayer` |
|---|---|---|
| Needs | Mouse presses and releases | The whole game and a level |
| Offers | Selected square, waiting promotion | Whether it is thinking, and `Stop()` |
| Runs | At once, in the main thread | For seconds, in a second thread |

`App` would have to ask which kind it has before using almost any of this, and
then the base class hides nothing.

## Consequences

- `App::IsComputersTurn()` is the only place that decides between them.
- `GameSetup` says which side the computer plays. Its `computer` field is empty
  when two people play.
- A third kind of player, such as one over a network, would be a reason to look
  at this again.
