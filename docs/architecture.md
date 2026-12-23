# Architecture

The game is split into layers, and each layer knows only about the ones below
it. This page is the map: what exists, where it lives, and which rules must stay
true.

## Layers

```mermaid
flowchart TD
    app["app<br/>window, input, side panel"] --> render["render<br/>drawing"]
    app --> ai["ai<br/>computer player"]
    render --> core["core<br/>chess rules"]
    ai --> core
```

| Layer | State |
|---|---|
| `app` | Opens the window, turns clicks into moves, shows the side panel |
| `core` | Knows all the [chess rules](chess-rules.md) |
| `render` | [Draws](rendering.md) the board and pieces |
| `ai` | Planned |

## Rules that must stay true

- **`core` and `ai` never use OpenGL or window code.** In the
  [2019 version](review-of-2019-code.md) moves happened while drawing, so the
  rules could not be tested on their own.
- **`LegalMoves()` is the only place that knows how pieces move.** Highlighting,
  clicking and the computer player all ask it, so they cannot disagree.
- **Only `Game` changes a game.** It refuses illegal moves, so it can never hold
  an impossible position.
- **An object that acquires a resource releases it.** See below.

## Who does what in `app`

| Class | Its one job |
|---|---|
| `App` | Connect everything and run the main loop |
| `Window` | Own the window |
| `Gui` | Own Dear ImGui, the library for buttons and text, and read the mouse |
| `SidePanel` | Show the status, buttons and moves, and report which button was pressed |
| `DrawPromotionPicker()` | Ask what a pawn should become |
| `HumanPlayer` | Turn clicks into a move |

Only `App` knows all the others. `SidePanel` does not undo a move itself; it
returns `PanelAction::kUndo`, and `App` asks `Game` to do it. `HumanPlayer` also
only suggests a move. So there is one place to look when the game changes in an
unexpected way.

## From a click to a move

```mermaid
flowchart LR
    click["Click"] --> square["BoardLayout<br/>which square?"]
    square --> player["HumanPlayer<br/>select or move?"]
    player --> game["Game<br/>play it"]
    game --> draw["BoardView<br/>draw the result"]
```

The first click selects a piece. The second plays a move if `LegalMoves()`
contains it, and otherwise selects another piece or cancels. When a pawn reaches
the last rank, `HumanPlayer` waits until the player has chosen a new piece.
Clicking elsewhere on the board cancels the move.

## Resources clean up after themselves

An OpenGL window must be closed, and GLFW shut down, however the program ends.
Doing that by hand means remembering it on every path out of a function.

The `Window` class does it once. Opening acquires the window, and the destructor
releases it. C++ runs a destructor automatically when its object goes away, much
like `with` in Python or `using` in C#. The C++ name for this is RAII, "resource
acquisition is initialization".

`Window` cannot be copied, because two objects would then both try to close the
same window.

## When something goes wrong

`Window::Open()` returns `nullptr` if there is no screen or no OpenGL 3.3, after
telling the user why. On Windows that is a message box, since a game has no
console there.

## The main loop

```mermaid
flowchart LR
    input["React to the mouse"] --> draw["Draw"] --> swap["Swap buffers"]
    swap -- "3 times" --> input
    swap --> wait["Wait for events"] --> input
```

Drawing happens on a hidden image, the back buffer. Swapping shows it in one
step, so a half-drawn board is never visible. The program then sleeps until
there is a click, key press or resize, because a chess board does not change on
its own. [Decision 0014](decisions/0014-draw-a-few-frames-per-event.md) explains
why each event is drawn three times.
