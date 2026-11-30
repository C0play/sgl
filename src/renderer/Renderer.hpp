#pragma once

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

    const Renderer &
    add(const engine::Mesh &mesh, const engine::Shader &shader, const glm::mat4 &model);
    const Renderer &
    add(const engine::Mesh &mesh,
        const engine::Shader &shader,
        const std::vector<glm::mat4> &models);

    void draw(const glm::mat4 &vp, float time);

  private:
    std::vector<Object> objects;
};
} // namespace engine
