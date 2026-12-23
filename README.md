# 2D Chess OpenGL

A chess game drawn entirely from triangles and rectangles with OpenGL.

> [!NOTE]
> This is a 2019 college project, rebuilt with modern C++ and OpenGL for Linux
> and Windows.

![A finished game. The mouse rests on the last move, which is explained in words](docs/images/board.png)

- Play against the computer on three levels, or against another person
- All chess rules, including castling, en passant, promotion and every draw
- Click or drag the pieces; possible moves, the last move and check are marked
- A move list you can read without knowing chess notation, with every move
  explained in words
- Square names, captured pieces, undo and a board that can be turned around

## Download

Get the file for your system from the
[releases page](https://github.com/eslam5464/2d-chess-opengl/releases) and unpack
it. There is nothing to install.

| System | File | Start the game |
|---|---|---|
| Linux | `chess2d-…-linux-x86_64.tar.gz` | Run `./chess2d` in the unpacked folder |
| Windows | `chess2d-…-windows-amd64.zip` | Open `chess2d.exe` |

You need a graphics driver with OpenGL 3.3. On Linux, the system must be about as
new as Ubuntu 22.04 (glibc 2.35).

Windows may warn that it does not know the program, because it is not signed. If
you trust this download, choose **More info** and then **Run anyway**. You can also
[check where it was built](docs/releasing.md#checking-a-download).

## Build it yourself

On Linux, with the [required packages](docs/building.md#linux) installed:

```bash
cmake --preset linux-release
cmake --build --preset linux-release
./build/linux-release/bin/chess2d
```

Click a piece and then a square, or drag it there. **New game** lets you choose
the opponent, your colour and the level. The
[user interface](docs/user-interface.md) page explains the rest.
[Building the game](docs/building.md) covers Windows, and how to make a Windows
executable on Linux.

## The 2019 version

![A piece being selected and moved in the 2019 version](docs/images/2019/demo.gif)

The original code is kept under the `v1.0-college` tag:

```bash
git checkout v1.0-college
```

<details>
<summary>Slides from the 2019 presentation</summary>

![Splitting a rook into smaller shapes](docs/images/2019/slide-1.jpg)
![Resizing the shapes](docs/images/2019/slide-2.jpg)
![The information stored for each piece](docs/images/2019/slide-3.jpg)
![The square and triangle functions](docs/images/2019/slide-4.jpg)
![Drawing a pawn](docs/images/2019/slide-5.jpg)
![How pieces show their possible moves](docs/images/2019/slide-6.jpg)

</details>

## Documentation

Want the technical details? See [docs/](docs/README.md) for in-depth
explanations and the reasoning behind each decision.
