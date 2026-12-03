#pragma once

#include <glm/ext/matrix_float4x4.hpp>
#include <vector>

#include "renderer/mesh/Mesh.hpp"
#include "shader/Shader.hpp"

namespace engine
{
struct Light
{
    glm::vec3 pos;
    glm::vec3 color;
};

struct Material
{
    glm::vec3 color;
    float shininess = 0.3f;
};

struct RenderRequest
{
    const Mesh *mesh;
    const Shader *shader;
    const Material *material;
    glm::mat4 model;
};

struct FrameContext
{
    glm::mat4 view_projection;
    glm::vec3 camera_pos;
    const std::vector<Light> &lights;
    float time = 0.0f;
};

struct InstanceData
{
    glm::mat4 model;
    glm::mat3 normal;
    glm::vec3 color;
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
    std::vector<RenderRequest> requests;
    std::vector<InstanceData> instances;
    unsigned int instance_vbo = 0;

    void sort_requests();
    void draw_batch(const RenderRequest &req, const FrameContext &context);
};
} // namespace engine
