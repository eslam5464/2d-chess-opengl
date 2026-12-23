cmake_minimum_required(VERSION 3.22...4.5)
project(chess2d VERSION 2.0.0 LANGUAGES C CXX)

option(CHESS2D_WARNINGS_AS_ERRORS "Fail the build on compiler warnings" OFF)
option(CHESS2D_SANITIZERS "Detect memory errors and undefined behaviour" OFF)

# Link the MSVC runtime into the program, so that users do not have to install
# the Visual C++ redistributable. Must be set before any target is created.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin")

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")
include(ProjectOptions)
include(Dependencies)
include(CTest)

add_subdirectory(src)
