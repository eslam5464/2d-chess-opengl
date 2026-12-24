# 2D Chess OpenGL

Chess against the computer or a friend, for Linux and Windows. Every piece is
drawn from triangles and rectangles. This is a 2019 college project, rebuilt with
C++20 and OpenGL 3.3.

![A game against the computer: moving by click and by drag, castling, and a move explained in words](docs/images/demo.gif)

- Three levels of computer opponent, or two people at one computer
- All chess rules, including castling, en passant, promotion and every draw
- A move list you can read without knowing chess notation

## Download

The game is a single file, and there is nothing to install.

| System | Download | Start the game |
|---|---|---|
| Windows | [**chess2d-windows.exe**](https://github.com/eslam5464/2d-chess-opengl/releases/latest/download/chess2d-windows.exe) | Open the file |
| Linux | [**chess2d-linux**](https://github.com/eslam5464/2d-chess-opengl/releases/latest/download/chess2d-linux) | `chmod +x chess2d-linux`, then `./chess2d-linux` |

To skip the `chmod` command on Linux, get the `.tar.gz` file from the
[releases page](https://github.com/eslam5464/2d-chess-opengl/releases/latest)
instead. Unpack it and run `./chess2d` in the new folder. The page has a `.zip`
file for Windows too.

You need a graphics driver with OpenGL 3.3. On Linux, the system must be about as
new as Ubuntu 22.04 (glibc 2.35).

> [!NOTE]
> Windows may warn that it does not know the program, because it is not signed.
> If you trust this download, choose **More info** and then **Run anyway**. You
> can also [check where it was built](docs/releasing.md#checking-a-download). See the
> [code signing policy](docs/code-signing-policy.md) for the plan to sign it.

## How to play

| To do this | Do that |
|---|---|
| Move a piece | Click it and then a square, or drag it there |
| Cancel | Click the selected piece again |
| Choose the opponent, your colour and the level | The game asks when it opens; later, press **New game** |
| Take a move back | **Undo**. Against the computer, its answer goes too |
| See the board from the other side | **Flip board** |
| Understand an earlier move | Rest the mouse on it in the move list |
| Change square names, sliding and the FPS limit | **Settings**; Escape closes it |

While a piece is selected, a diamond marks each square it can move to, and three
corners mark each piece it can take. The [user interface](docs/user-interface.md)
page has the details.

## Build it yourself

On Linux, with the [required packages](docs/building.md#linux) installed:

```bash
git clone https://github.com/eslam5464/2d-chess-opengl.git
cd 2d-chess-opengl
cmake --preset linux-release
cmake --build --preset linux-release
./build/linux-release/bin/chess2d
```

[Building the game](docs/building.md) covers Windows, and how to make a Windows
executable on Linux.

## 2019 and now

| 2019 | Now |
|---|---|
| ![A piece being selected and moved in the 2019 version](docs/images/2019/demo.gif) | ![A finished game in the new version](docs/images/board.png) |

| | 2019 | Now |
|---|---|---|
| Players | One colour, no turns | Two people, or one and the computer |
| Rules | Movement only, with bugs | All of them, checked against published counts |
| Movement rules in the code | Written twice, and the copies disagreed | Written once |
| Drawing | One corner at a time | Shaders, everything in one go |
| Tests | None | Run on Linux and Windows for every change |
| Runs on | One Windows computer setup | Linux and Windows |

The [review of the 2019 code](docs/review-of-2019-code.md) tells the story, with
the slides from the original presentation. The code itself is kept under the
`v1.0-college` tag.

## Documentation

[docs/](docs/README.md) explains how everything works, and the reasoning behind
each decision. A good place to start is the
[architecture](docs/architecture.md).

## Licence

[MIT](LICENSE). The game includes [GLFW](https://www.glfw.org/),
[Dear ImGui](https://github.com/ocornut/imgui) and a loader made with
[glad](https://github.com/Dav1dde/glad), which have their own licences.
