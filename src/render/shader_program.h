#ifndef CHESS2D_RENDER_SHADER_PROGRAM_H_
#define CHESS2D_RENDER_SHADER_PROGRAM_H_

#include <memory>
#include <string>

#include "render/geometry.h"

namespace chess2d {

// Owns a program that runs on the graphics card. It has two parts: the vertex
// shader places each corner of a triangle, and the fragment shader colours each
// pixel inside. Needs an open Window for its whole life.
class ShaderProgram {
 public:
  // Compiles both parts. Returns nullptr and fills in `error` with the driver's
  // message if that fails.
  static std::unique_ptr<ShaderProgram> Create(const char* vertex_source,
                                               const char* fragment_source,
                                               std::string& error);

  ~ShaderProgram();
  ShaderProgram(const ShaderProgram&) = delete;
  ShaderProgram& operator=(const ShaderProgram&) = delete;

  // Makes this the program that the next draw calls use.
  void Use() const;

  // Sets a shader input that is the same for the whole draw call, known as a
  // uniform. The program must be in use.
  void SetSize(const char* name, Size size) const;

 private:
  explicit ShaderProgram(unsigned int id) : id_(id) {}

  unsigned int id_;
};

}  // namespace chess2d

#endif  // CHESS2D_RENDER_SHADER_PROGRAM_H_
