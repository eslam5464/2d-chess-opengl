# The rules of chess. Must not link to anything that needs a screen.
add_library(chess2d_core STATIC
  castling.cc
  draw_rules.cc
  game.cc
  material.cc
  move_description.cc
  move_generation.cc
  names.cc
  notation.cc
  position.cc
  square.cc)
target_link_libraries(chess2d_core PUBLIC chess2d_options)
