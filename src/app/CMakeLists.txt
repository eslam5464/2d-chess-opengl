# Turns the mouse into moves. No window code, so tests need no screen.
add_library(chess2d_input STATIC human_player.cc)
target_link_libraries(chess2d_input PUBLIC chess2d_core)

# Runs a game between its players. No window code either.
add_library(chess2d_match STATIC match.cc)
target_link_libraries(chess2d_match PUBLIC chess2d_ai)

# WIN32 stops Windows from opening a console window beside the game.
add_executable(chess2d WIN32
  app.cc
  board_overlay.cc
  error_message.cc
  frame_limiter.cc
  frame_rate.cc
  gui.cc
  main.cc
  move_list.cc
  new_game_view.cc
  panel_parts.cc
  piece_picture.cc
  promotion_picker.cc
  settings_view.cc
  side_panel.cc
  slide.cc
  window.cc)
target_link_libraries(chess2d PRIVATE
  chess2d_input chess2d_match chess2d_render glad glfw imgui)
target_compile_definitions(chess2d PRIVATE
  CHESS2D_VERSION="${PROJECT_VERSION}")
if(WIN32)
  target_link_libraries(chess2d PRIVATE winmm)  # Precise sleeping
  enable_language(RC)
  configure_file(version.rc.in version.rc @ONLY)
  target_sources(chess2d PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/version.rc")
endif()
if(MSVC)
  # WIN32 programs expect WinMain(). Keep the portable main() instead.
  target_link_options(chess2d PRIVATE /ENTRY:mainCRTStartup)
endif()

# Proves that the finished program starts, without needing a screen.
add_test(NAME app_reports_version COMMAND chess2d --version)
set_tests_properties(app_reports_version PROPERTIES
  PASS_REGULAR_EXPRESSION "chess2d ${PROJECT_VERSION}")
