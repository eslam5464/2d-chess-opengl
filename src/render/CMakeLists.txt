# Where things are on the screen. Plain arithmetic, so tests need no window.
add_library(chess2d_layout STATIC board_layout.cc)
target_link_libraries(chess2d_layout PUBLIC chess2d_core)

add_library(chess2d_render STATIC
  board_mesh.cc
  board_view.cc
  mesh.cc
  piece_mesh.cc
  piece_shapes.cc
  shader_program.cc
  vertex_buffer.cc)
target_link_libraries(chess2d_render PUBLIC chess2d_layout PRIVATE glad)
