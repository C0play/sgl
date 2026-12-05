#include <algorithm>
#include <cstddef>
#include <format>
#include <glm/ext/vector_float3.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <tuple>
#include <vector>

#include "Constants.hpp"
#include "Renderer.hpp"

namespace
{

void set_mat_attribute(unsigned int base_loc, int dimensions, GLsizei stride, size_t base_offset)
{
    for (int i = 0; i < dimensions; ++i)
    {
        unsigned int loc = base_loc + i;
        glEnableVertexAttribArray(loc);
        glVertexAttribPointer(
            loc,
            dimensions,
            GL_FLOAT,
            GL_FALSE,
            stride,
            reinterpret_cast<void *>(base_offset + i * dimensions * sizeof(float))
        );
        glVertexAttribDivisor(loc, 1);
    }
}

void set_vec_attribute(unsigned int base_loc, int dimensions, GLsizei stride, size_t base_offset)
{
    unsigned int loc = base_loc;
    glEnableVertexAttribArray(loc);
    glVertexAttribPointer(
        loc,
        dimensions,
        GL_FLOAT,
        GL_FALSE,
        stride,
        reinterpret_cast<void *>(base_offset)
    );
    glVertexAttribDivisor(loc, 1);
}

void set_lights(const std::vector<engine::Light> &lights, const engine::Shader *shader)
{
    int i = 0;
    for (const engine::Light &light : lights)
    {
        std::string pref = std::format("uLights[{}].", i);
        shader->set_vec4(pref + "pos", light.pos);
        shader->set_vec4(pref + "color", light.color);
        shader->set_float(pref + "linear", light.linear);
        shader->set_float(pref + "quadratic", light.quadratic);
        i++;
    }
}
} // namespace

namespace engine
{

Renderer::Renderer() { glGenBuffers(1, &instance_vbo); }
Renderer::~Renderer() { glDeleteBuffers(1, &instance_vbo); }

void Renderer::submit(
    const Mesh &mesh, const Material &material, const Shader &shader, const glm::mat4 &model
)
{
    if (material.color.a < 1.0f)
    {
        transparent_requests.push_back(
            {.mesh = &mesh, .shader = &shader, .material = &material, .model = model}
        );
    }
    else
    {
        opaque_requests.push_back(
            {.mesh = &mesh, .shader = &shader, .material = &material, .model = model}
        );
    }
}

void Renderer::draw(const FrameContext &context)
{
    if (opaque_requests.empty())
        return;

    sort_opaque_requests();
    sort_transparent_requests(context);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);

    glDisable(GL_BLEND);
    glDepthMask(GL_TRUE);

    process_requests(context, opaque_requests);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    process_requests(context, transparent_requests);

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

void Renderer::sort_opaque_requests()
{
    std::sort(
        opaque_requests.begin(),
        opaque_requests.end(),
        [](const RenderRequest &a, const RenderRequest &b) {
            return std::tie(a.shader, a.mesh) > std::tie(b.shader, b.mesh);
        }
    );
}

void Renderer::sort_transparent_requests(const FrameContext &context)
{
    const glm::vec3 &camera_pos = context.camera_pos;
    std::sort(
        opaque_requests.begin(),
        opaque_requests.end(),
        [&camera_pos](const RenderRequest &a, const RenderRequest &b) {
            return glm::length(glm::vec3(a.model[3]) - camera_pos) <
                   glm::length(glm::vec3(b.model[3]) - camera_pos);
        }
    );
}

void Renderer::process_requests(const FrameContext &context, std::vector<RenderRequest> &requests)
{
    RenderRequest *prev = &requests[0];

    for (RenderRequest &req : requests)
    {
        if (not(req.mesh == prev->mesh and req.shader == prev->shader))
        {
            draw_batch(*prev, context);
            instances.clear();
        }
        instances.push_back({
            .model = req.model,
            .normal = glm::mat3(glm::transpose(glm::inverse(req.model))),
            .color = req.material->color,
            .shininess = req.material->shininess,
        });
        prev = &req;
    }
    draw_batch(*prev, context);
    requests.clear();
    instances.clear();
}

void Renderer::draw_batch(const RenderRequest &req, const FrameContext &context)
{

    req.mesh->bind();

    glBindBuffer(GL_ARRAY_BUFFER, instance_vbo);
    glBufferData(
        GL_ARRAY_BUFFER,
        instances.size() * sizeof(InstanceData),
        instances.data(),
        GL_STREAM_DRAW
    );

    set_mat_attribute(attrib::MODEL_MAT, 4, sizeof(InstanceData), offsetof(InstanceData, model));
    set_mat_attribute(attrib::NORMAL_MAT, 3, sizeof(InstanceData), offsetof(InstanceData, normal));
    set_vec_attribute(
        attrib::MATERIAL_COLOR,
        4,
        sizeof(InstanceData),
        offsetof(InstanceData, color)
    );
    set_vec_attribute(
        attrib::MATERIAL_SHININESS,
        1,
        sizeof(InstanceData),
        offsetof(InstanceData, shininess)
    );

    req.shader->use();
    req.shader->set_float("uTime", context.time);
    req.shader->set_mat4("uViewProjectionMatrix", context.view_projection);
    req.shader->set_vec3("uCameraPos", context.camera_pos);
    req.shader->set_int("uLightCount", context.lights.size());
    set_lights(context.lights, req.shader);

    glDrawElementsInstanced(
        GL_TRIANGLES,
        req.mesh->get_indices_count(),
        GL_UNSIGNED_INT,
        0,
        instances.size()
    );
}

} // namespace engine
