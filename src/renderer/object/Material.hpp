#pragma once

#include <glm/ext/vector_float4.hpp>

namespace engine
{

struct Material
{
    glm::vec4 color;
    float shininess = 0.3f;
    bool double_sided = false;
};

} // namespace engine
