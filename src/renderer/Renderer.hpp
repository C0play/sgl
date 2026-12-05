#pragma once

#include <glm/ext/matrix_float4x4.hpp>
#include <vector>

#include "renderer/Lights.hpp"
#include "renderer/mesh/Mesh.hpp"
#include "shader/Shader.hpp"

namespace engine
{

struct Material
{
    glm::vec4 color;
    float shininess = 0.3f;
    bool double_sided = false;
};

struct RenderRequest
{
    const Mesh *mesh;
    const Shader *shader;
    const Material *material;
    glm::mat4 model;

    bool same_batch(const RenderRequest &other) const
    {
        return this->mesh == other.mesh and this->shader == other.shader and
               this->material->double_sided == other.material->double_sided;
    }
};

struct FrameContext
{
    const glm::mat4 &view_projection;
    const glm::vec3 &camera_pos;
    const std::vector<DirectionalLight> &dir_lights = {};
    const std::vector<PointLight> &point_lights = {};
    const std::vector<SpotLight> &spot_lights = {};
    float time = 0.0f;
};

struct InstanceData
{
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
        const Mesh &mesh, const Material &material, const Shader &shader, const glm::mat4 &model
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
} // namespace engine
