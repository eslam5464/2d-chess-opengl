# Rendering

This page explains how a chess position becomes a picture, from one triangle to a
full board. The code is in `src/render/`.

## The path to the screen

```mermaid
flowchart LR
    position["Position<br/>and highlights"] --> mesh["Mesh<br/>list of triangles"]
    layout["BoardLayout<br/>where squares are"] --> mesh
    mesh --> buffer["VertexBuffer<br/>copy to graphics card"]
    buffer --> vertex["Vertex shader<br/>place each corner"]
    vertex --> fragment["Fragment shader<br/>colour each pixel"]
    fragment --> screen["Window"]
```

| Type | Its one job |
|---|---|
| `BoardLayout` | Say where each square is, and which square is at a point |
| `piece_shapes` | Describe the pieces as numbers |
| `Mesh` | Collect coloured triangles |
| `VertexBuffer` | Own memory on the graphics card |
| `ShaderProgram` | Own the small programs that run on the graphics card |
| `BuildBoardMesh()` | Decide what a position looks like: squares, marks and pieces |
| `AddPiece()` | Turn one piece into triangles, for the board and the side panel |
| `BoardView` | Send that to the graphics card and draw it |

## What changed since 2019

The old code sent one corner at a time with `glVertex2f`. Each call goes through
the driver, and modern OpenGL removed it.

Now the program prepares all triangles in ordinary memory, copies them to the
graphics card at once, and draws them with one call. The start position is about
5,400 triangles.

## The two shaders

A shader is a small program that runs on the graphics card, many copies at a
time.

- **The vertex shader** runs once for each corner. We measure in pixels from the
  top left, like the mouse. OpenGL measures from -1 to 1 with up as positive, so
  the shader converts.
- **The fragment shader** runs for each pixel inside a triangle. Ours returns the
  triangle's colour.

They are text inside the program and are compiled by the graphics driver when the
game starts. If the driver refuses them, the player sees its message.

## The pieces

Each piece is a list of rectangles and right-angled triangles, the same shapes as
in [2019](review-of-2019-code.md). Only the pawn has a new shape. The numbers are fractions of the piece's size,
so pieces stay sharp at any window size.

**Outlines** make a white piece visible on a light square. The piece is drawn
eight times in the outline colour, each time moved a little in another direction,
then once more on top in its own colour. What sticks out is the outline.

**Smooth edges** come from multisampling. The graphics card measures each pixel
at four places and mixes the results, so slanted lines do not look like stairs.

## Highlights

`BuildBoardMesh()` receives a `Highlights` value that says which squares to mark.
`App` decides what they are.

| Mark | Meaning |
|---|---|
| Orange square | The selected piece |
| Diamond | An empty square it can move to |
| Three corners | A piece it can capture. The fourth holds the name of the square |
| Yellow squares | The last move |
| Blue squares | An earlier move that the mouse rests on in the list |
| Red square | A king in check |

The colour of a mark is mixed with the colour of the square, so light and dark
squares stay different. The diamonds and corners are triangles too.

## Pieces in the air

A dragged or sliding piece must cover everything else on the board, also the names
of the squares. Dear ImGui writes those names after `BoardView` has finished. So
`BoardView` leaves such pieces out, and `BoardOverlay` draws them last. It uses
the same `AddPiece()`, so the piece does not change its look.

## The side panel

[Dear ImGui](decisions/0013-dear-imgui-for-the-side-panel.md) draws the panel
over the finished board. The board gets the rest of the window, and
`BoardLayout` centres it there.

## From a click to a square

`BoardLayout` answers two questions: where is a square, and which square is here?
Drawing uses the first and clicking uses the second. Both come from the same
numbers, so they cannot disagree. In 2019 the click code assumed an 800 by 600
window and was wrong after a resize.

On high-density screens the mouse is reported in larger units than the pixels we
draw. `ToFramebufferPixels()` converts between them.

This part is plain arithmetic, so it is a separate library, `chess2d_layout`, and
its tests need no screen.
