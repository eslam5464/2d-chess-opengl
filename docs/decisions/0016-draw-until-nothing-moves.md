# 0016: Draw until nothing moves

- Status: accepted, replaces [0014](0014-draw-a-few-frames-per-event.md)
- Date: 2026-12-24

## Context

Decision 0014 drew three frames for each event and then slept. Dragged and
sliding pieces change the picture without a click. Reading the mouse only after
every third frame would also make a dragged piece lag behind.

Players also want to limit the frames per second (FPS).

## Options

1. **Draw all the time.** Simple, but uses power for a picture that does not
   change.
2. **A separate loop while something moves.** Two loops have to stay the same.
3. **One loop that reads input after every frame, and sleeps after three frames
   in which nothing moved and no input was waiting.**

## Decision

Option 3. `App::IsMoving()` is the only place that says whether something moves.

`FrameLimiter` sleeps between frames for a limit of 30 or 60. Otherwise the
screen sets the speed, or nothing does if the player chooses "Unlimited".

## Consequences

- An idle game still uses almost no processor time.
- No click is lost, for the reason explained in 0014.
- A new animation only has to be added to `App::IsMoving()`.
- Input that arrives between two frames starts the count again. Otherwise the
  result of a quick click could stay invisible until the mouse moves.
- Windows wakes sleeping programs only about 64 times a second. `FrameLimiter`
  asks for more precise sleeping while the game runs.
