#pragma once

#include <functional>
#include <glm/ext/matrix_float4x4.hpp>
#include <vector>

#include "Object.hpp"
#include "mesh/Mesh.hpp"
#include "shader/Shader.hpp"

namespace engine
{

class Renderer
{
  public:
    Renderer() {};
    ~Renderer() {};

    int
    add(const engine::Mesh &mesh,
        const engine::Shader &shader,
        const glm::mat4 &model,
        const glm::mat4 &normal);
    int
    add(const engine::Mesh &mesh,
        const engine::Shader &shader,
        const std::vector<glm::mat4> &models,
        const std::vector<glm::mat4> &normals);

    void
    set_uniforms(int object_id, const std::vector<std::function<void(const Shader &)>> &uniforms);

    void draw();

  private:
    std::vector<Object> objects;
};
} // namespace engine
