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

| Layer | What it does |
|---|---|
| `app` | Opens the window, turns the mouse into moves, shows the side panel |
| `core` | Knows all the [chess rules](chess-rules.md) |
| `render` | [Draws](rendering.md) the board and pieces |
| `ai` | Chooses moves for the [computer player](computer-player.md) |

## Rules that must stay true

- **`core` and `ai` never use OpenGL or window code.** In the
  [2019 version](review-of-2019-code.md) moves happened while drawing, so the
  rules could not be tested on their own.
- **`LegalMoves()` is the only place that knows how pieces move.** Highlighting,
  clicking and the computer player all ask it, so they cannot disagree.
- **Only `Game` changes a game.** It refuses illegal moves, so it can never hold
  an impossible position. `Match` owns the current one.
- **An object that acquires a resource releases it.** See below.

## Who does what in `app`

| Class | Its one job |
|---|---|
| `App` | Connect everything and run the main loop |
| `Window` | Own the window |
| `Gui` | Own Dear ImGui, the library for buttons and text, and read the mouse |
| `SidePanel` | Show the status, buttons and captured pieces, and report what the player did |
| `MoveList` | Show the moves, and explain the one under the mouse |
| `DrawNewGameView()` | Ask who plays, on which side and how well |
| `DrawSettingsView()` | Let the player change the settings |
| `BoardOverlay` | Draw square names and pieces in the air on top of the board |
| `DrawPromotionPicker()` | Ask what a pawn should become |
| `Match` | Know who plays: whose turn it is, when the computer thinks, what an undo takes back |
| `HumanPlayer` | Turn pressing, dragging and releasing the mouse into a move |
| `Slide` | Know where a sliding piece is at this moment |
| `FrameLimiter` | Wait, so that no more pictures are drawn than the player wants |
| `FrameRate` | Measure how many pictures are drawn |

Only `App` knows all the others. `SidePanel` does not undo a move itself; it
sets `undo` in its `PanelResult`, and `App` asks `Match` to do it. `HumanPlayer` also
only suggests a move. So there is one place to look when the game changes in an
unexpected way.

`HumanPlayer` and `Match` use no window code. They are separate libraries,
`chess2d_input` and `chess2d_match`, so their tests need no screen.

## From the mouse to a move

```mermaid
flowchart LR
    click["Press or release"] --> square["BoardLayout<br/>which square?"]
    square --> player["HumanPlayer<br/>select or move?"]
    player --> game["Game<br/>play it"]
    game --> draw["BoardView<br/>draw the result"]
```

The player can click twice or drag; [User interface](user-interface.md) lists the
exact rules. Either way a move is played only if `LegalMoves()` contains it. When
a pawn reaches the last rank, `HumanPlayer` waits until the player has chosen a
new piece. Clicking elsewhere on the board cancels the move.

`ComputerPlayer`, in `src/ai/`, also only suggests a move.
[Decision 0017](decisions/0017-no-common-player-interface.md) explains why the
two kinds of player share no base class.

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
    swap --> limit["Wait for the<br/>FPS limit"]
    limit -- "something moves" --> input
    limit -- "nothing moves" --> wait["Sleep until<br/>an event"] --> input
```

Drawing happens on a hidden image, the back buffer. Swapping shows it in one
step, so a half-drawn board is never visible.

While a piece is dragged or slides, the program keeps drawing. Otherwise it sleeps
until there is a click, key press or resize.
[Decision 0016](decisions/0016-draw-until-nothing-moves.md) explains the details.
The computer thinks on a
[second thread](computer-player.md#thinking-without-freezing-the-window), which
wakes the loop when it has a move.
