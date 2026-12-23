# Libraries downloaded at configure time. The hash makes the build stop if a
# download is ever different from the one we tested.
include(FetchContent)

set(BUILD_SHARED_LIBS OFF)
set(GLFW_BUILD_DOCS OFF)
set(GLFW_INSTALL OFF)
set(USE_MSVC_RUNTIME_LIBRARY_DLL OFF)

FetchContent_Declare(glfw
  URL https://github.com/glfw/glfw/archive/refs/tags/3.5.1.tar.gz
  URL_HASH
    SHA256=5234f4f29473e9a06bc7847d8371858dd135d38466eeeaa652fdc9f8f9ff0c20)
FetchContent_MakeAvailable(glfw)

# Loads the OpenGL functions from the graphics driver. Generated code; see
# third_party/README.md.
add_library(glad STATIC "${PROJECT_SOURCE_DIR}/third_party/glad/src/gl.c")
target_include_directories(glad SYSTEM PUBLIC
  "${PROJECT_SOURCE_DIR}/third_party/glad/include")
