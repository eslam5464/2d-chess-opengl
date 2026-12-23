# 0002: Keep one guide for all AI agents

- Status: accepted
- Date: 2026-12-23

## Context

AI coding agents read instruction files from a repository. Many read
`AGENTS.md`, an open format. Claude Code reads `CLAUDE.md` first.

## Options

1. **Two full files.** Works, but the copies drift apart.
2. **Make `CLAUDE.md` a symbolic link.** One text, but Git on Windows often
   checks a link out as a plain text file.
3. **Make `CLAUDE.md` a one-line import of `AGENTS.md`.**

## Decision

Option 3. `CLAUDE.md` contains only `@AGENTS.md`, which Claude Code replaces
with that file's contents. This is the approach
[its documentation](https://code.claude.com/docs/en/memory) recommends.

## Consequences

- Edit `AGENTS.md` only.
- Keep it short, because long instruction files are followed less reliably.
  Detail belongs in `docs/`.
- Locally installed agent skills are not committed. They are a personal setup
  and not part of the game.
