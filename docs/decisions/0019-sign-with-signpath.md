# 0019: Sign the Windows program through SignPath Foundation

- Status: accepted, waiting for an application
- Date: 2026-12-24

## Context

Windows warns about programs that it does not know. The first thing many players
see is "Windows protected your PC".

## Options

[Microsoft compares them](https://learn.microsoft.com/windows/apps/package-and-deploy/code-signing-options):

1. **A self-signed certificate.** Free, but Windows shows the same warning as
   without a signature. Anyone can make one with any name.
2. **SignPath Foundation.** Free for open source projects that it accepts. The
   warning can still appear until enough people have downloaded the program.
3. **The Microsoft Store.** Free and without a warning, but the game would need
   another kind of package and a review for each version.
4. **A paid certificate.** About 150 dollars a year or more, and the warning can
   still appear at first.

## Decision

Option 2. It keeps the single file, costs nothing, and fits how releases are
already made: by GitHub, from public code.

## Consequences

- SignPath decides whom to accept. For programs it
  [asks for a known project](https://signpath.org/terms), so the application makes
  sense once the game has some users.
- The program must name its product and version. `src/app/version.rc.in` does that.
- The [code signing policy](../code-signing-policy.md) must be easy to find.
- Once accepted, the signing step goes between building and making the downloads,
  so that the checksums and the build record cover the signed file.
- Someone has to approve each release by hand.
