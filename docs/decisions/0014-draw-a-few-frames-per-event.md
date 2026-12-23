# 0014: Draw a few frames for each event

- Status: replaced by [0016](0016-draw-until-nothing-moves.md)
- Date: 2026-12-23

## Context

The program sleeps until something happens. Dear ImGui expects a program that
draws all the time, and spreads quick input over several frames: the mouse
arrives, the button goes down, the button comes up. With one frame for each event,
the end of a click could wait until the mouse moved again.

## Options

1. **Draw all the time**, about 60 times a second, as many games do.
2. **Draw a fixed number of frames** after each event.
3. **Draw at least three frames, and go on until no input is waiting.**

## Decision

Option 3. Option 1 uses power for a picture that does not change. Option 2 is
simpler, but in a test with very fast clicks the program went to sleep with
clicks still waiting.

Three frames are the minimum because a new window, such as the promotion choice,
needs one to appear, one to find its size and one to react to the mouse.

## Consequences

- An idle game still uses almost no processor time.
- No click is lost, however quickly it follows another.
- Animations would need another rule, because nothing happens while they run.
