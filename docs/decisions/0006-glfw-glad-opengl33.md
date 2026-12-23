# 0006: Use OpenGL 3.3 with GLFW and glad

- Status: accepted
- Date: 2026-12-23

## Context

The 2019 version used freeglut and `glBegin`/`glEnd`, which are not part of the
modern OpenGL core profile. OpenGL itself only draws. Opening a window and
finding the driver's functions need separate libraries.

## Options

1. **Stay with freeglut.** It takes over the main loop, and it encourages the
   old way of drawing.
2. **SDL or raylib.** Capable, but raylib hides OpenGL, which this project is
   meant to teach, and SDL covers far more than we need.
3. **GLFW for the window, glad for the functions.**

## Decision

Option 3, with OpenGL 3.3 core. OpenGL 4.6 is the newest version, but 3.3
already has the modern approach of shaders and buffers, and it runs on much
older computers.

glad exists because OpenGL functions live in the graphics driver, so their
addresses are only known when the program runs. glad looks them up.

## Consequences

- We write our own main loop, so we control when to draw and when to sleep.
- Using an old function such as `glBegin` is a compile error, because glad was
  generated for the core profile only.
- The generated glad files are committed, so building does not need Python.
