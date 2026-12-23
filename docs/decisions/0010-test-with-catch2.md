# 0010: Test with Catch2

- Status: accepted
- Date: 2026-12-23

## Context

The rules are written test-first, so the project needs a test library.

## Options

1. **GoogleTest.** The most widely used, and it includes mocks.
2. **Catch2.** Test names are plain sentences, and one `CHECK` covers every kind
   of comparison.
3. **No library**, only `assert`. It stops at the first failure and does not show
   the values.

## Decision

Option 2. Names such as "A rook stops at the first piece in its way" make the
test list read like the rules of chess. We do not need mocks.

## Consequences

- Catch2 is downloaded and compiled on the first build, which makes that build
  slower. It is not part of the game that players download.
- Configure with `-DBUILD_TESTING=OFF` to leave it out.
