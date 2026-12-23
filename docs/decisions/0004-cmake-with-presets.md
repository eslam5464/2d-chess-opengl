# 0004: Build with CMake and presets

- Status: accepted
- Date: 2026-12-23

## Context

The 2019 project could be built only with Visual Studio 2015, on a computer
where the libraries were in specific `C:\` folders. The game now has to build on
Linux and Windows.

## Options

1. **A Visual Studio solution and a Makefile.** Two build descriptions to keep
   the same.
2. **Meson.** Pleasant to write, but GLFW and Catch2 are built with CMake.
3. **CMake.** One description that generates the right files for each system.

## Decision

Option 3, with a minimum version of 3.22, which Ubuntu 22.04 includes.

- **Targets, not global settings.** Our warning flags live in
  `chess2d_options`. Only code that links to it gets them, so libraries are not
  affected.
- **Presets.** `CMakePresets.json` gives each long list of options a short name.
  People and GitHub run the same commands.

## Consequences

- `cmake --preset linux-release` works the same on every Linux computer.
- Linux can also produce a Windows `.exe` through the `mingw-release` preset.
- Visual Studio and VS Code read the presets directly.
