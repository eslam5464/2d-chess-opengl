# Building the game

This page shows how to turn the source code into an executable for Linux or
Windows. Each system needs a few tools once, followed by the same three
commands. Start with the source code:

```bash
git clone https://github.com/eslam5464/2d-chess-opengl.git
cd 2d-chess-opengl
```

> [!TIP]
> The first configure downloads GLFW and Dear ImGui, so it needs an internet
> connection.

## Linux

```bash
sudo apt install g++ cmake ninja-build pkg-config xorg-dev libwayland-dev \
  libxkbcommon-dev libgl1-mesa-dev

cmake --preset linux-release
cmake --build --preset linux-release
ctest --preset linux-release
```

The executable is `build/linux-release/bin/chess2d`. The package names are for
Ubuntu, Debian and Linux Mint.

## Windows

Install [Git](https://git-scm.com/) and
[Visual Studio](https://visualstudio.microsoft.com/) with the "Desktop
development with C++" workload, which includes CMake and Ninja. Open
**x64 Native Tools Command Prompt** from the Start menu and go to the project
folder:

```bat
cmake --preset windows-release
cmake --build --preset windows-release
ctest --preset windows-release
```

The executable is `build\windows-release\bin\chess2d.exe`.

## A Windows executable, built on Linux

MinGW-w64 is a version of GCC that produces Windows programs. Wine runs them on
Linux, which is handy for a quick check. A real Windows computer is still the
proper test.

```bash
sudo apt install mingw-w64 wine

cmake --preset mingw-release
cmake --build --preset mingw-release
ctest --preset mingw-release
```

The executable is `build/mingw-release/bin/chess2d.exe`.

## Development build

`linux-debug` treats warnings as errors and turns on two sanitizers. These are
checks compiled into the program: AddressSanitizer reports invalid memory use,
and UndefinedBehaviorSanitizer reports code whose result C++ does not define.

```bash
cmake --preset linux-debug
cmake --build --preset linux-debug
ctest --preset linux-debug
ASAN_OPTIONS=detect_leaks=0 ./build/linux-debug/bin/chess2d
```

`detect_leaks=0` is only for running the game. Graphics libraries keep some
memory until the program ends, which would be reported as leaks. The other
checks stay on, and tests still check for leaks.

## Format and lint

```bash
sudo apt install clang-format clang-tidy

git ls-files 'src/*.cc' 'src/*.h' 'tests/*.cc' 'tests/*.h' | xargs clang-format -i
git ls-files 'src/*.cc' 'tests/*.cc' | xargs clang-tidy --quiet -p build/linux-debug
```

Build `linux-debug` before linting. GitHub runs version 14 of both tools; other
versions may format a few lines differently.

> [!NOTE]
> If clang-tidy says `'string' file not found`, it has picked a GCC version
> whose C++ headers are missing. On Ubuntu 22.04 and Linux Mint 21, run
> `sudo apt install libstdc++-12-dev`.

## What the executables need

Each build is a single file. The C++ library is inside it, so there is nothing
else to install. [Publishing a release](releasing.md) explains how they are packed.

| System | Needs |
|---|---|
| Linux | A desktop, an OpenGL 3.3 driver, and glibc at least as new as on the computer that built it (2.35 for the published download) |
| Windows | 64-bit Windows and an OpenGL 3.3 driver |
