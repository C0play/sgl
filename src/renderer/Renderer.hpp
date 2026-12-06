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

namespace engine
{

struct RenderRequest3D {
    const Mesh *mesh;
    const Shader *shader;
    const Material *material;
    glm::mat4 model;

    bool same_batch(const RenderRequest3D &other) const
    {
        return this->mesh == other.mesh and this->shader == other.shader and
               this->material->double_sided == other.material->double_sided;
    }
};

struct FrameContext3D {
    const glm::mat4 &view_projection;
    const glm::vec3 &camera_pos;
    const std::vector<DirectionalLight> &dir_lights = {};
    const std::vector<PointLight> &point_lights = {};
    const std::vector<SpotLight> &spot_lights = {};
    float time = 0.0f;
};

struct InstanceData3D {
    glm::mat4 model;
    glm::mat3 normal;
    glm::vec4 color;
    float shininess;
};

class Renderer3D
{
  public:
    Renderer3D();
    ~Renderer3D();

    Renderer3D(const Renderer3D &) = delete;
    Renderer3D &operator=(const Renderer3D &) = delete;

    void submit(
        const Mesh &mesh, const Material &material, const Shader &shader, const glm::mat4 &model
    );
    void draw(const FrameContext3D &context);

  private:
    std::vector<RenderRequest3D> opaque_requests;
    std::vector<RenderRequest3D> transparent_requests;
    std::vector<InstanceData3D> instances;
    unsigned int instance_vbo = 0;

    void process_requests(const FrameContext3D &context, std::vector<RenderRequest3D> &requests);

    void sort_opaque_requests();
    void sort_transparent_requests(const FrameContext3D &context);

    void draw_batch(const RenderRequest3D &req, const FrameContext3D &context);
};

namespace UIElement
{
struct RectangleType {};
inline constexpr RectangleType Rectangle{};

struct RectangleRoundedType {};
inline constexpr RectangleRoundedType RectangleRounded{};

struct CircleType {};
inline constexpr CircleType Circle{};
} // namespace UIElement

struct InstanceDataUI {
    glm::mat4 model;
    glm::vec4 color;
    glm::vec2 size;
    float corner_radius;
};

class RendererUI
{
  public:
    explicit RendererUI(const Shader &shader);
    ~RendererUI();

    RendererUI(const RendererUI &) = delete;
    RendererUI &operator=(const RendererUI &) = delete;

    void submit(
        UIElement::RectangleType,
        const glm::vec2 &pos,
        const glm::vec2 &size,
        const glm::vec4 &color
    );
    void submit(
        UIElement::RectangleRoundedType,
        const glm::vec2 &pos,
        const glm::vec2 &size,
        float radius,
        const glm::vec4 &color
    );
    void
    submit(UIElement::CircleType, const glm::vec2 &center, float radius, const glm::vec4 &color);

    void draw(float viewport_width, float viewport_height);

  private:
    std::vector<InstanceDataUI> instances;

    Mesh quad_mesh = shape::make_quad();
    const Shader *shader;

    unsigned int instance_vbo = 0;
};

} // namespace engine
