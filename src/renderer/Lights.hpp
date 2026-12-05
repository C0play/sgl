#include <glm/ext/vector_float3.hpp>

namespace engine
{
struct DirectionalLight
{
    glm::vec3 direction;

    glm::vec3 color;
};

struct PointLight
{
    glm::vec3 pos;

    glm::vec3 color;
    float linear;
    float quadratic;
};

struct SpotLight
{
    glm::vec3 pos;
    glm::vec3 direction;

    glm::vec3 color;
    float linear;
    float quadratic;

    float inner_cutoff;
    float outer_cutoff;
};
} // namespace engine
