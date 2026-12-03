#pragma once

#include "glad/gl.h"
#include <glm/ext/matrix_float4x4.hpp>
#include <string>
#include <unordered_set>
#include <vector>

namespace engine
{
class Shader
{
  public:
    Shader(std::string vertex, std::string fragment);
    ~Shader();

    void set_mat4(unsigned int location, const glm::mat4 &M) const;
    void set_int(unsigned int location, int val) const;
    void set_float(unsigned int location, float val) const;
    void set_vec3(unsigned int location, const glm::vec3 &v) const;
    void set_vec3(unsigned int location, const std::vector<glm::vec3> &data) const;
    // TODO: add uniform setters

    void use() const;

  private:
    unsigned int program_id;
    unsigned int vertex_id;
    unsigned int fragment_id;
    std::unordered_set<unsigned int> active_uniforms;

    void cache_active_uniforms();
    std::string from_file(std::string path);
};
} // namespace engine
