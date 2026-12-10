#pragma once

#include "glad/gl.h"
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/vector_float2.hpp>
#include <string>
#include <unordered_map>
#include <vector>

#include "Composer.hpp"

namespace engine::asset
{
class Shader
{
  public:
    Shader(
        std::string vertex,
        std::string fragment,
        std::vector<shader::Define> vertex_defines = {},
        std::vector<shader::Define> fragment_defines = {}
    );
    ~Shader();

    template <typename T> void set(const std::string &name, const T &value) const
    {
        auto it = uniforms.find(name);
        if (it == uniforms.end())
            return;

        set(it->second, value);
    }
    void use() const;

  private:
    unsigned int program_id;
    unsigned int vertex_id;
    unsigned int fragment_id;
    std::unordered_map<std::string, unsigned int> uniforms;
    shader::ShaderComposer vertex_composer;
    shader::ShaderComposer fragment_composer;

    void cache_active_uniforms();

    void set(unsigned int location, const glm::mat4 &M) const;
    void set(unsigned int location, int val) const;
    void set(unsigned int location, float val) const;
    void set(unsigned int location, const glm::vec2 &v) const;
    void set(unsigned int location, const glm::vec3 &v) const;
    void set(unsigned int location, const std::vector<glm::vec3> &vectors) const;
    void set(unsigned int location, const glm::vec4 &v) const;
};
} // namespace engine::asset
