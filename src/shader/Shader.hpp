#pragma once

#include "../../libs/glad/gl.h"
#include <string>

namespace engine
{
class Shader
{
  public:
    Shader(std::string vertex, std::string fragment);
    ~Shader();

    // TODO: add uniform setters

    void use() const;

  private:
    unsigned int program_id;
    unsigned int vertex_id;
    unsigned int fragment_id;

    std::string from_file(std::string path);
    void throw_on_fail(std::string msg, GLuint id, bool linking);
};
} // namespace engine
