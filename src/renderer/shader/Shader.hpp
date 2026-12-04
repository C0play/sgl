#pragma once

#include "glad/gl.h"
#include <glm/ext/matrix_float4x4.hpp>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine
{
class Shader
{
  public:
    Shader(std::string vertex, std::string fragment);
    ~Shader();

    void set_mat4(const std::string &name, const glm::mat4 &M) const;
    void set_int(const std::string &name, int val) const;
    void set_float(const std::string &name, float val) const;
    void set_vec3(const std::string &name, const glm::vec3 &v) const;
    void set_vec3(const std::string &name, const std::vector<glm::vec3> &data) const;
    void set_vec4(const std::string &name, const glm::vec4 &v) const;
    // TODO: add uniform setters

    void use() const;

  private:
    unsigned int program_id;
    unsigned int vertex_id;
    unsigned int fragment_id;
    std::unordered_map<std::string, unsigned int> uniforms;

    void cache_active_uniforms();
    std::string from_file(std::string path);
};
} // namespace engine
