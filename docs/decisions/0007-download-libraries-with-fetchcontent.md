# 0007: Download libraries with FetchContent

- Status: accepted
- Date: 2026-12-23

## Context

The 2019 project expected libraries in fixed folders and committed their DLLs.
Anyone else had to find the right versions.

## Options

1. **System packages.** Versions differ between systems, and Windows has none.
2. **A package manager such as vcpkg or Conan.** Best for many dependencies, but
   one more tool to install and learn.
3. **CMake's FetchContent.** CMake downloads and builds the source itself.

## Decision

Option 3. The game needs only a few small libraries. Each has an exact version
and a SHA-256 hash, so the build stops if a download is not the file we tested.

## Consequences

- Cloning and building is enough. No library has to be installed by hand.
- The first configure needs the internet and takes longer.
- Libraries are linked into the program, so there are no DLLs to ship.
- Updating a library means changing its version and hash in
  `cmake/Dependencies.cmake`.
