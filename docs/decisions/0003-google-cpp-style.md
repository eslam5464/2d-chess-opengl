# 0003: Follow the Google C++ Style Guide

- Status: accepted
- Date: 2026-12-23

## Context

The 2019 code mixes naming styles, such as `actWidth_X`, `movCount` and
`draw_pieceRook`. A shared style lets a reader see at a glance what a name is.

## Options

1. **Write our own rules.** Flexible, but every rule needs a discussion.
2. **C++ Core Guidelines.** Excellent on design, but light on formatting.
3. **Google C++ Style Guide.** Complete, widely known, and supported by
   standard tools.

## Decision

Option 3, enforced by `clang-format` for layout and `clang-tidy` for naming and
common mistakes.

Function comments are plain sentences that start with a verb. The `Args:` and
`Returns:` sections often linked with Google style come from its *Python* guide.
The C++ guide does not use them.

## Consequences

- Layout is never debated in review, because the tool decides.
- Our code does not throw exceptions, as the guide asks. Functions that can fail
  say so in their return type.
- Libraries keep their own style, so calls such as `glfwInit()` look different
  from ours.
