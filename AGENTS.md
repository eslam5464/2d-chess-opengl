# 2D Chess OpenGL: guide for AI agents

A desktop chess game in C++20 and OpenGL 3.3 for Linux and Windows. It is a
rebuild of a 2019 college project and a learning project, so clear code and
clear reasons matter as much as working features.

**Status:** the chess rules are complete and the window shows the board. Moving
pieces with the mouse comes next.

## Commands

```bash
cmake --preset linux-debug          # configure; also linux-release, mingw-release
cmake --build --preset linux-debug  # build
ctest --preset linux-debug          # test

# Format, then lint (needs a linux-debug build)
git ls-files 'src/*.cc' 'src/*.h' 'tests/*.cc' 'tests/*.h' | xargs clang-format -i
git ls-files 'src/*.cc' 'tests/*.cc' | xargs clang-tidy --quiet -p build/linux-debug
```

Run the debug game with `ASAN_OPTIONS=detect_leaks=0`. Setup and Windows steps
are in `docs/building.md`.

## Where things go

| Path | Holds | May depend on |
|---|---|---|
| `src/core/` | Chess rules: position, moves, game history | Standard library only |
| `src/ai/` | Computer player's search | `core` |
| `src/render/` | OpenGL drawing | `core` |
| `src/app/` | Window, input, side panel, `main.cc` | Everything above |
| `tests/` | Tests | What they test |
| `cmake/` | Compiler settings, library versions, toolchains | |
| `third_party/` | Generated or copied code | Nothing of ours |
| `docs/` | Explanations and decisions | |

`core` and `ai` must never include OpenGL or window code. This keeps the rules
testable without a screen.

## Code style

Google C++ Style Guide. `.clang-format` and `.clang-tidy` enforce it.

- `PascalCase` types and functions, `snake_case` variables, `member_`,
  `kConstant`. Files are `snake_case.h` and `snake_case.cc`.
- Comment every class and every function that is not obvious. Start with a verb
  and say what a caller needs to know. Do not use `Args:` or `Returns:`.
- Inside functions, comment why, not what.

```cpp
// Returns every legal move for the side to move. Moves that would leave
// that side's own king in check are excluded. Empty means checkmate or
// stalemate; use IsInCheck() to tell them apart.
std::vector<Move> LegalMoves(const Position& position);
```

## Design

- Write for the next reader: small functions with one job, early returns, named
  constants, no global state, `enum class` instead of `bool` flags.
- Apply SOLID and OOP where they make code easier to read, test or change.
  Prefer composition to inheritance. Add an interface only when there are two
  real implementations.
- Keep one source of truth. Highlighting, clicking and the computer player all
  use the same legal move function.
- Own system resources with RAII: acquire in the constructor, release in the
  destructor.
- Our code does not throw exceptions.

## Tests

Work test-first: one failing test, just enough code to pass, repeat. Test only
through these public interfaces:

1. `Game` and `Position`: the rules
2. `BestMove()`: the computer player
3. Screen point to board square: clicks after resizing or flipping

Take expected results from an outside source such as published perft counts,
never from our own code.

## Working with the owner

- Explain what changed, why, and the idea behind it, for an engineer who is new
  to C++ and OpenGL.
- Work in phases and stop for questions after each one.
- Use these skills when they are installed: `caveman` (full) for every chat
  reply, `eli5` for explanations, `tdd` for features and fixes. Code, commits
  and documentation stay in normal English.

## Branches and commits

- Name branches `type/short-description` in lowercase with hyphens, such as
  `feature/chess-rules` or `fix/knight-moves`. Types: `feature`, `fix`, `docs`,
  `refactor`, `test`, `chore`. Do not use an AI tool's name as the type.
- Open one pull request per phase of work, on its own branch. Name the branch
  after what it adds, never after the phase.
- If it builds on a pull request that is not merged yet, use that branch as the
  base.
- Start commit messages with a verb, such as "Add castling". Say why in the
  body when it is not obvious.
- AI agents end every commit message with a `Co-Authored-By:` line naming
  themselves, such as `Co-Authored-By: Claude <noreply@anthropic.com>`. Claude
  Code reads its line from `.claude/settings.json`.

## Limits

- **Always:** run the tests, and update `docs/` in the same change as the code.
  Record a significant choice in `docs/decisions/`.
- **Ask first:** adding a dependency, pushing, tagging, or publishing a release.
- **Never:** commit build output, or edit `third_party/` by hand.
