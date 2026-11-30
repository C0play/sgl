#pragma once

#include "shader/Shader.hpp"
#include <glm/ext/matrix_float4x4.hpp>

namespace engine
{

struct Object
{
    const Shader &shader;
    size_t instance_count;
    size_t indices_count;

    unsigned int vertex_vbo;
    unsigned int instance_vbo;
    unsigned int ebo;
    unsigned int vao;
};

} // namespace engine
