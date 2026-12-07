#pragma once

#include "glad/gl.h"
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/vector_float2.hpp>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine::asset
{
class Shader
{
  public:
    Shader(std::string vertex, std::string fragment);
    ~Shader();

    void set(const std::string &name, const glm::mat4 &M) const;
    void set(const std::string &name, int val) const;
    void set(const std::string &name, float val) const;
    void set(const std::string &name, const glm::vec2 &v) const;
    void set(const std::string &name, const glm::vec3 &v) const;
    void set(const std::string &name, const std::vector<glm::vec3> &vectors) const;
    void set(const std::string &name, const glm::vec4 &v) const;

    void use() const;

  private:
    unsigned int program_id;
    unsigned int vertex_id;
    unsigned int fragment_id;
    std::unordered_map<std::string, unsigned int> uniforms;

    void cache_active_uniforms();
    std::string from_file(std::string path);
};
} // namespace engine::asset
