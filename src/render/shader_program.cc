#include "render/shader_program.h"

#include <glad/gl.h>

#include <array>

namespace chess2d {
namespace {

// Compiles one part and attaches it to the program.
bool AttachShader(GLuint program, GLenum type, const char* source,
                  std::string& error) {
  const GLuint shader = glCreateShader(type);
  glShaderSource(shader, 1, &source, nullptr);
  glCompileShader(shader);

  GLint compiled = GL_FALSE;
  glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
  if (compiled == GL_TRUE) {
    glAttachShader(program, shader);
  } else {
    std::array<char, 1024> log = {};
    glGetShaderInfoLog(shader, static_cast<GLsizei>(log.size()), nullptr,
                       log.data());
    error = log.data();
  }
  // OpenGL keeps an attached shader alive until the program is deleted.
  glDeleteShader(shader);
  return compiled == GL_TRUE;
}

bool Link(GLuint program, std::string& error) {
  glLinkProgram(program);
  GLint linked = GL_FALSE;
  glGetProgramiv(program, GL_LINK_STATUS, &linked);
  if (linked == GL_TRUE) return true;

  std::array<char, 1024> log = {};
  glGetProgramInfoLog(program, static_cast<GLsizei>(log.size()), nullptr,
                      log.data());
  error = log.data();
  return false;
}

}  // namespace

std::unique_ptr<ShaderProgram> ShaderProgram::Create(
    const char* vertex_source, const char* fragment_source,
    std::string& error) {
  std::unique_ptr<ShaderProgram> program(new ShaderProgram(glCreateProgram()));
  const bool ready =
      AttachShader(program->id_, GL_VERTEX_SHADER, vertex_source, error) &&
      AttachShader(program->id_, GL_FRAGMENT_SHADER, fragment_source, error) &&
      Link(program->id_, error);
  if (!ready) return nullptr;
  return program;
}

ShaderProgram::~ShaderProgram() { glDeleteProgram(id_); }

void ShaderProgram::Use() const { glUseProgram(id_); }

void ShaderProgram::SetSize(const char* name, Size size) const {
  glUniform2f(glGetUniformLocation(id_, name), static_cast<float>(size.width),
              static_cast<float>(size.height));
}

}  // namespace chess2d
