# Settings shared by all of our own targets. Link to chess2d_options to get
# them. Libraries we download do not, so their warnings are not ours to fix.
add_library(chess2d_options INTERFACE)
target_compile_features(chess2d_options INTERFACE cxx_std_20)
target_include_directories(chess2d_options INTERFACE
  "${PROJECT_SOURCE_DIR}/src")

if(MSVC)
  target_compile_options(chess2d_options INTERFACE /W4 /permissive- /utf-8)
else()
  target_compile_options(chess2d_options INTERFACE
    -Wall -Wextra -Wpedantic -Wshadow -Wconversion)
endif()

if(CHESS2D_WARNINGS_AS_ERRORS)
  target_compile_options(chess2d_options INTERFACE
    $<IF:$<CXX_COMPILER_ID:MSVC>,/WX,-Werror>)
endif()

if(CHESS2D_SANITIZERS)
  set(sanitizer_flags -fsanitize=address,undefined -fno-omit-frame-pointer)
  target_compile_options(chess2d_options INTERFACE ${sanitizer_flags})
  target_link_options(chess2d_options INTERFACE ${sanitizer_flags})
elseif(MINGW)
  # One self-contained .exe that needs no compiler DLLs beside it.
  target_link_options(chess2d_options INTERFACE -static)
elseif(UNIX AND NOT APPLE)
  # The C++ library on an older system may lack functions that ours uses.
  target_link_options(chess2d_options INTERFACE
    -static-libstdc++ -static-libgcc)
endif()
