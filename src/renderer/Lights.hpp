#pragma once

#include <glm/ext/vector_float3.hpp>

namespace engine::asset::light
{
struct Directional {
    glm::vec3 direction;

    glm::vec3 color;
};

struct Point {
    glm::vec3 pos;

    glm::vec3 color;
    float linear;
    float quadratic;
};

struct Spot {
    glm::vec3 pos;
    glm::vec3 direction;

    glm::vec3 color;
    float linear;
    float quadratic;

    float inner_cutoff;
    float outer_cutoff;
};
} // namespace engine::asset::light
