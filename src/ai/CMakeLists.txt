find_package(Threads REQUIRED)

# The computer player. Must not link to anything that needs a screen.
add_library(chess2d_ai STATIC
  best_move.cc
  computer_player.cc
  evaluation.cc
  level.cc)
target_link_libraries(chess2d_ai PUBLIC chess2d_core Threads::Threads)
