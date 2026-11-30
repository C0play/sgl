#pragma once

#include "../../libs/glad/gl.h"
#include <glm/ext/matrix_float4x4.hpp>
#include <string>

namespace engine
{
class Shader
{
  public:
    Shader(std::string vertex, std::string fragment);
    ~Shader();

    void setMat4(unsigned int location, glm::mat4 &M) const;
    void setFloat(unsigned int location, float val) const;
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
