# Documentation

These pages explain how the project works and why it was built that way. Each
page is added together with the feature it describes.

| Read this | To find out |
|---|---|
| [Architecture](architecture.md) | How the code is organized and which rules must stay true |
| [Chess rules](chess-rules.md) | How legal moves are found, how a game ends, and how we know it is right |
| [Computer player](computer-player.md) | How the computer chooses a move, and thinks without freezing the window |
| [User interface](user-interface.md) | What the player sees, and why it looks that way |
| [Rendering](rendering.md) | How a position becomes triangles, and triangles a picture |
| [Building the game](building.md) | How to make a Linux or Windows executable |
| [Publishing a release](releasing.md) | How a version tag becomes downloads for Linux and Windows |
| [Code signing policy](code-signing-policy.md) | How the Windows program will be signed, and who is responsible |
| [Review of the 2019 code](review-of-2019-code.md) | What the original did well, what went wrong, and what the rebuild learns from it |
| [Ideas](ideas.md) | What could be added later |

## Decisions

Each page records one choice: the situation, the options, what was chosen and
why, and what follows from it.

| # | Decision |
|---|---|
| [0001](decisions/0001-rebuild-instead-of-refactor.md) | Rebuild instead of refactoring the 2019 code |
| [0002](decisions/0002-one-guide-for-ai-agents.md) | Keep one guide for all AI agents |
| [0003](decisions/0003-google-cpp-style.md) | Follow the Google C++ Style Guide |
| [0004](decisions/0004-cmake-with-presets.md) | Build with CMake and presets |
| [0005](decisions/0005-cpp20.md) | Use C++20 |
| [0006](decisions/0006-glfw-glad-opengl33.md) | Use OpenGL 3.3 with GLFW and glad |
| [0007](decisions/0007-download-libraries-with-fetchcontent.md) | Download libraries with FetchContent |
| [0008](decisions/0008-try-moves-on-a-copy.md) | Find legal moves by trying them on a copy |
| [0009](decisions/0009-no-class-per-piece.md) | Do not give each kind of piece its own class |
| [0010](decisions/0010-test-with-catch2.md) | Test with Catch2 |
| [0011](decisions/0011-keep-the-2019-shapes.md) | Keep the 2019 piece shapes, stored as data |
| [0012](decisions/0012-rebuild-the-picture-every-time.md) | Rebuild the whole picture every time |
| [0013](decisions/0013-dear-imgui-for-the-side-panel.md) | Use Dear ImGui for the side panel |
| [0014](decisions/0014-draw-a-few-frames-per-event.md) | Draw a few frames for each event (replaced by 0016) |
| [0015](decisions/0015-move-list-without-notation.md) | Show moves without chess notation |
| [0016](decisions/0016-draw-until-nothing-moves.md) | Draw until nothing moves |
| [0017](decisions/0017-no-common-player-interface.md) | Do not give human and computer players a common interface |
| [0018](decisions/0018-publish-what-ci-tested.md) | Publish the packages that CI built and tested |
| [0019](decisions/0019-sign-with-signpath.md) | Sign the Windows program through SignPath Foundation |
