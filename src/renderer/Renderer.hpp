#pragma once

#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/vector_float2.hpp>
#include <glm/ext/vector_float4.hpp>
#include <vector>

#include "renderer/Lights.hpp"
#include "renderer/object/Material.hpp"
#include "renderer/object/Mesh.hpp"
#include "shader/Shader.hpp"
#include "shapes/Shapes.hpp"

namespace engine::renderer
{
struct RenderRequest {
    const asset::Mesh *mesh;
    const asset::Shader *shader;
    const asset::Material *material;
    glm::mat4 model;

    bool same_batch(const RenderRequest &other) const
    {
        return this->mesh == other.mesh and this->shader == other.shader and
               this->material->double_sided == other.material->double_sided;
    }
};

struct FrameContext {
    const glm::mat4 &view_projection;
    const glm::vec3 &camera_pos;
    const std::vector<asset::light::Directional> &dir_lights = {};
    const std::vector<asset::light::Point> &point_lights = {};
    const std::vector<asset::light::Spot> &spot_lights = {};
    float time = 0.0f;
};

struct InstanceData {
    glm::mat4 model;
    glm::mat3 normal;
    glm::vec4 color;
    float shininess;
};

class Renderer
{
  public:
    Renderer();
    ~Renderer();

    Renderer(const Renderer &) = delete;
    Renderer &operator=(const Renderer &) = delete;

    void submit(
        const asset::Mesh &mesh,
        const asset::Material &material,
        const asset::Shader &shader,
        const glm::mat4 &model
    );
    void draw(const FrameContext &context);

  private:
    std::vector<RenderRequest> opaque_requests;
    std::vector<RenderRequest> transparent_requests;
    std::vector<InstanceData> instances;
    unsigned int instance_vbo = 0;

    void process_requests(const FrameContext &context, std::vector<RenderRequest> &requests);

    void sort_opaque_requests();
    void sort_transparent_requests(const FrameContext &context);

    void draw_batch(const RenderRequest &req, const FrameContext &context);
};
} // namespace engine::renderer

namespace engine::renderer::ui
{

namespace element
{
struct RectangleType {};
inline constexpr RectangleType Rectangle{};

struct RectangleRoundedType {};
inline constexpr RectangleRoundedType RectangleRounded{};

struct CircleType {};
inline constexpr CircleType Circle{};
} // namespace element

struct InstanceData {
    glm::mat4 model;
    glm::vec4 color;
    glm::vec2 size;
    float corner_radius;
};

class Renderer
{
  public:
    explicit Renderer(const asset::Shader &shader);
    ~Renderer();

    Renderer(const Renderer &) = delete;
    Renderer &operator=(const Renderer &) = delete;

    void submit(
        element::RectangleType, const glm::vec2 &pos, const glm::vec2 &size, const glm::vec4 &color
    );
    void submit(
        element::RectangleRoundedType,
        const glm::vec2 &pos,
        const glm::vec2 &size,
        float radius,
        const glm::vec4 &color
    );
    void submit(element::CircleType, const glm::vec2 &center, float radius, const glm::vec4 &color);

    void draw(float viewport_width, float viewport_height);

  private:
    std::vector<InstanceData> instances;

    asset::Mesh quad_mesh = asset::shape::make_quad();
    const asset::Shader *shader;

    unsigned int instance_vbo = 0;
};

} // namespace engine::renderer::ui
