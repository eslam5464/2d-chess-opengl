# 0001: Rebuild instead of refactoring the 2019 code

- Status: accepted
- Date: 2026-12-23

## Context

The 2019 version mixes rules, drawing and input in one file, uses OpenGL
functions removed from the modern core profile, and builds only with Visual
Studio 2015. See the [review](../review-of-2019-code.md).

## Options

1. **Refactor step by step.** Usually the safest choice, because the program
   keeps working throughout.
2. **Keep the old code in a `legacy/` folder** beside the new code.
3. **Tag the old code, then rebuild in a clean repository.**

## Decision

Option 3. Refactoring pays off when there is working behaviour to protect. Here
nearly every part changes: the rules, the graphics and the build. There are also
no tests to show that a refactoring step was safe.

A `legacy/` folder would leave code that nobody builds next to code that
everybody reads. Git already keeps the old version.

## Consequences

- `git checkout v1.0-college` brings the original back at any time.
- History was not rewritten, so the old compiled files remain in past commits.
  The repository is under 1 MB, so removing them is not worth breaking links.
- The piece designs carry over. The rest is written again.
