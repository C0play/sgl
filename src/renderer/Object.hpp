#pragma once

#include "../mesh/Mesh.hpp"
#include "../shader/Shader.hpp"
#include <glm/ext/matrix_float4x4.hpp>
#include <vector>

namespace engine
{

struct Object
{
    const Mesh &mesh;
    const Shader &shader;
    std::vector<glm::mat4> models;

    unsigned int vertex_vbo;
    unsigned int instance_vbo;
    unsigned int ebo;
    unsigned int vao;
};

} // namespace engine
