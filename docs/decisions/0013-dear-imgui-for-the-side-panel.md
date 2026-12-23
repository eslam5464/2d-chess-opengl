# 0013: Use Dear ImGui for the side panel

- Status: accepted
- Date: 2026-12-23

## Context

The game needs text and buttons: whose turn it is, the moves so far, undo and new
game. OpenGL draws triangles and knows nothing about either.

## Options

1. **Write it ourselves.** This means loading a font, placing letters, and
   building buttons and a scrolling list.
2. **Use a large toolkit** such as Qt. It would take over the window and make the
   program much bigger.
3. **Use Dear ImGui**, a small library made for tools inside OpenGL programs.

## Decision

Option 3. It works with the GLFW window we already have and is compiled into the
program, so there is nothing extra to install.

Its style is "immediate mode": the program describes all buttons again for every
frame, and `ImGui::Button()` returns true when the button was pressed. There is
no second copy of the game's state to keep up to date, which fits
[0012](0012-rebuild-the-picture-every-time.md).

## Consequences

- Only `gui.cc` and `side_panel.cc` use the library, so it could be replaced.
- It has no CMake file, so `cmake/Dependencies.cmake` lists its source files.
- `gui.cc` includes one internal header, to ask whether input is still waiting.
  Check that place when updating the library.
