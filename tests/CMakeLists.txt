add_executable(core_tests
  core/game_test.cc
  core/material_test.cc
  core/move_description_test.cc
  core/move_generation_test.cc
  core/perft_test.cc
  core/position_test.cc)
target_link_libraries(core_tests PRIVATE
  chess2d_core Catch2::Catch2WithMain)
target_include_directories(core_tests PRIVATE "${PROJECT_SOURCE_DIR}")

# Counting positions takes the longest, so it can run beside the other tests.
add_test(NAME core_rules COMMAND core_tests "~[perft]")
add_test(NAME core_perft COMMAND core_tests "[perft]")

add_executable(render_tests render/board_layout_test.cc)
target_link_libraries(render_tests PRIVATE
  chess2d_layout Catch2::Catch2WithMain)
add_test(NAME board_layout COMMAND render_tests)

add_executable(input_tests app/human_player_test.cc)
target_link_libraries(input_tests PRIVATE
  chess2d_input Catch2::Catch2WithMain)
target_include_directories(input_tests PRIVATE "${PROJECT_SOURCE_DIR}")
add_test(NAME mouse_input COMMAND input_tests)

add_executable(ai_tests ai/best_move_test.cc)
target_link_libraries(ai_tests PRIVATE
  chess2d_ai Catch2::Catch2WithMain)
target_include_directories(ai_tests PRIVATE "${PROJECT_SOURCE_DIR}")
add_test(NAME computer_player COMMAND ai_tests)

add_executable(match_tests app/match_test.cc)
target_link_libraries(match_tests PRIVATE
  chess2d_match Catch2::Catch2WithMain)
target_include_directories(match_tests PRIVATE "${PROJECT_SOURCE_DIR}")
add_test(NAME match COMMAND match_tests)
