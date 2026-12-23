# Review of the 2019 code

The original is a chess board you can move pieces around on, written for a
college graphics course. This page lists what was worth keeping and which
problems shaped the rebuild.

File and line references are to the `v1.0-college` tag. To look around in it:

```bash
git checkout v1.0-college
```

## What it did well

- **Pieces made from simple shapes.** Each piece is a few rectangles and
  triangles, sized as a fraction of its square, so it scales to any size. The
  rebuild keeps these designs.
- **Highlighted moves.** Selecting a piece shows where it can go.
- **Drawing helpers in their own file.** `shapes.cpp` is separate from
  `main.cpp`.

## The main lesson: one rule, written twice

The movement rules exist in two places. `mainCode()` uses them to draw
highlights, and `mouseClick()` uses them again to accept a click. The two copies
disagree.

![A rook on a3 with the pawn still on a2](images/2019/rook-jumps-pawn.png)

Here the rook started on a1, behind its own pawn. The game highlighted no moves
for it, which is correct. Clicking a3 moved it there anyway, straight over the
pawn, because the click code never checks whether the path is clear.

Fixing one `if` would hide this bug, not remove its cause. In the rebuild a
single function lists the legal moves, and everything else asks it.

## Other problems

| Problem | Where | Result |
|---|---|---|
| Moves are made while drawing | `mainCode()`, `main.cpp:246` | The rules cannot run, or be tested, without a window |
| `=` instead of `==` | `main.cpp:1096` | The condition is always true. Compiler warnings report it |
| `> 0` instead of `>= 0` | `main.cpp:482`, `1291` | A knight on b3 cannot move to a1 |
| Reads past the end of an array | `main.cpp:1389` onwards | Undefined behaviour for some clicks while a bishop is on the top row |
| Fixed 800x600 size | `mouseClick()` | Clicks land on the wrong square after resizing |
| a1 is a light square | `draw_board()` in `shapes.cpp` | The board is the wrong way round |
| Global variables and codes such as `flag == 99` | Throughout | Any function can change anything, and the numbers explain nothing |
| Compiled files and `C:\` paths in the repository | `Debug/`, `.vcxproj` | It builds only on a computer set up the same way |

It also has only one colour, with no turns, captures or check.

## The 2019 presentation

The slides explain the original design: how each piece is split into shapes, what
is stored for it, and how it shows its moves.

![Splitting a rook into smaller shapes](images/2019/slide-1.jpg)
![Resizing the shapes](images/2019/slide-2.jpg)
![The information stored for each piece](images/2019/slide-3.jpg)
![The square and triangle functions](images/2019/slide-4.jpg)
![Drawing a pawn](images/2019/slide-5.jpg)
![How pieces show their possible moves](images/2019/slide-6.jpg)
