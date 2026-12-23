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

if(BUILD_TESTING)
  FetchContent_Declare(catch2
    URL https://github.com/catchorg/Catch2/archive/refs/tags/v3.16.1.tar.gz
    URL_HASH
      SHA256=d16bd1b8b2364918bd472cb216394acb93bde6784890df0d91bccfb3f28d777d)
  FetchContent_MakeAvailable(catch2)
  # Match our own code. Older compilers default to a standard without
  # std::string_view, and Catch2 then leaves out functions that the tests need.
  target_compile_features(Catch2 PUBLIC cxx_std_20)
endif()

# Loads the OpenGL functions from the graphics driver. Generated code; see
# third_party/README.md.
add_library(glad STATIC "${PROJECT_SOURCE_DIR}/third_party/glad/src/gl.c")
target_include_directories(glad SYSTEM PUBLIC
  "${PROJECT_SOURCE_DIR}/third_party/glad/include")
