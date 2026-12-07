#include <algorithm>
#include <cstddef>
#include <format>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/vector_float2.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/ext/vector_float4.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <string>
#include <tuple>
#include <vector>

#include "Constants.hpp"
#include "Renderer.hpp"
#include "renderer/shader/Shader.hpp"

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

void set_light(
    const engine::asset::Shader &shader,
    const std::string &pref,
    const engine::asset::light::Directional &light
)
{
    shader.set(pref + "direction", light.direction);
    shader.set(pref + "color", light.color);
}

void set_light(
    const engine::asset::Shader &shader,
    const std::string &pref,
    const engine::asset::light::Point &light
)
{
    shader.set(pref + "pos", light.pos);
    shader.set(pref + "color", light.color);
    shader.set(pref + "linear", light.linear);
    shader.set(pref + "quadratic", light.quadratic);
}

void set_light(
    const engine::asset::Shader &shader,
    const std::string &pref,
    const engine::asset::light::Spot &light
)
{
    shader.set(pref + "pos", light.pos);
    shader.set(pref + "direction", light.direction);
    shader.set(pref + "color", light.color);
    shader.set(pref + "linear", light.linear);
    shader.set(pref + "quadratic", light.quadratic);
    shader.set(pref + "inner_cutoff", light.inner_cutoff);
    shader.set(pref + "outer_cutoff", light.outer_cutoff);
}

template <typename T>
void set_lights(
    const engine::asset::Shader &shader,
    const std::string &uniform_array_name,
    const std::string &uniform_count_name,
    const std::vector<T> &lights
)
{
    shader.set(std::string(uniform_count_name), static_cast<int>(lights.size()));
    for (size_t i = 0; i < lights.size(); ++i)
        set_light(shader, std::format("{}[{}].", uniform_array_name, i), lights[i]);
}

} // namespace

namespace engine::renderer
{

Renderer::Renderer() { glGenBuffers(1, &instance_vbo); }
Renderer::~Renderer() { glDeleteBuffers(1, &instance_vbo); }

void Renderer::submit(
    const asset::Mesh &mesh,
    const asset::Material &material,
    const asset::Shader &shader,
    const glm::mat4 &model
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
    sort_opaque_requests();
    sort_transparent_requests(context);

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
    glCullFace(GL_BACK);

    glDisable(GL_BLEND);
    glDepthMask(GL_TRUE);

    process_requests(context, opaque_requests);

    glEnable(GL_BLEND);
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
            return std::tie(a.material->double_sided, a.shader, a.mesh) <
                   std::tie(b.material->double_sided, b.shader, b.mesh);
        }
    );
}

void Renderer::sort_transparent_requests(const FrameContext &context)
{
    const glm::vec3 &camera_pos = context.camera_pos;
    std::sort(
        transparent_requests.begin(),
        transparent_requests.end(),
        [&camera_pos](const RenderRequest &a, const RenderRequest &b) {
            glm::vec3 da = glm::vec3(a.model[3]) - camera_pos;
            glm::vec3 db = glm::vec3(b.model[3]) - camera_pos;
            return glm::dot(da, da) > glm::dot(db, db);
        }
    );
}

void Renderer::process_requests(const FrameContext &context, std::vector<RenderRequest> &requests)
{
    if (requests.empty())
        return;

    RenderRequest *prev = &requests[0];

    for (RenderRequest &req : requests)
    {
        if (not prev->same_batch(req))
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

    if (req.material->double_sided)
        glDisable(GL_CULL_FACE);
    else
        glEnable(GL_CULL_FACE);

    glBindBuffer(GL_ARRAY_BUFFER, instance_vbo);
    glBufferData(
        GL_ARRAY_BUFFER,
        instances.size() * sizeof(InstanceData),
        instances.data(),
        GL_STREAM_DRAW
    );

    set_mat_attribute(
        vertex_attribute::MODEL_MAT,
        4,
        sizeof(InstanceData),
        offsetof(InstanceData, model)
    );
    set_mat_attribute(
        vertex_attribute::NORMAL_MAT,
        3,
        sizeof(InstanceData),
        offsetof(InstanceData, normal)
    );
    set_vec_attribute(
        vertex_attribute::MATERIAL_COLOR,
        4,
        sizeof(InstanceData),
        offsetof(InstanceData, color)
    );
    set_vec_attribute(
        vertex_attribute::MATERIAL_SHININESS,
        1,
        sizeof(InstanceData),
        offsetof(InstanceData, shininess)
    );

    req.shader->use();
    req.shader->set("uTime", context.time);
    req.shader->set("uViewProjectionMatrix", context.view_projection);
    req.shader->set("uCameraPos", context.camera_pos);
    set_lights(*req.shader, "uDirectionalLights", "uDirectionalLightCount", context.dir_lights);
    set_lights(*req.shader, "uPointLights", "uPointLightCount", context.point_lights);
    set_lights(*req.shader, "uSpotLights", "uSpotLightCount", context.spot_lights);

    glDrawElementsInstanced(
        GL_TRIANGLES,
        req.mesh->get_indices_count(),
        GL_UNSIGNED_INT,
        0,
        instances.size()
    );
}

} // namespace engine::renderer

namespace engine::renderer::ui
{

Renderer::Renderer(const asset::Shader &shader) : shader(&shader)
{
    glGenBuffers(1, &instance_vbo);
}
Renderer::~Renderer() { glDeleteBuffers(1, &instance_vbo); }

void Renderer::submit(
    element::RectangleRoundedType,
    const glm::vec2 &pos,
    const glm::vec2 &size,
    float radius,
    const glm::vec4 &color
)
{
    instances.push_back({
        .model = glm::scale(
            glm::translate(glm::mat4(1.0f), glm::vec3(pos, 0.0f)),
            glm::vec3(size, 1.0f)
        ),
        .color = color,
        .size = size,
        .corner_radius = radius,
    });
}

void Renderer::submit(
    element::RectangleType, const glm::vec2 &pos, const glm::vec2 &size, const glm::vec4 &color
)
{
    submit(element::RectangleRounded, pos, size, 0.0f, color);
}

void Renderer::submit(
    element::CircleType, const glm::vec2 &center, float radius, const glm::vec4 &color
)
{
    const glm::vec2 size(2.0f * radius);
    submit(element::RectangleRounded, center - glm::vec2(radius), size, radius, color);
}

void Renderer::draw(float viewport_width, float viewport_height)
{
    if (instances.empty())
        return;

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    quad_mesh.bind();

    glBindBuffer(GL_ARRAY_BUFFER, instance_vbo);
    glBufferData(
        GL_ARRAY_BUFFER,
        instances.size() * sizeof(InstanceData),
        instances.data(),
        GL_STREAM_DRAW
    );

    set_mat_attribute(
        vertex_attribute::MODEL_MAT,
        4,
        sizeof(InstanceData),
        offsetof(InstanceData, model)
    );
    set_vec_attribute(
        vertex_attribute::UI_COLOR,
        4,
        sizeof(InstanceData),
        offsetof(InstanceData, color)
    );
    set_vec_attribute(
        vertex_attribute::UI_SIZE,
        2,
        sizeof(InstanceData),
        offsetof(InstanceData, size)
    );
    set_vec_attribute(
        vertex_attribute::UI_RADIUS,
        1,
        sizeof(InstanceData),
        offsetof(InstanceData, corner_radius)
    );

    shader->use();
    shader->set("uProjectionMatrix", glm::ortho(0.0f, viewport_width, viewport_height, 0.0f));

    glDrawElementsInstanced(
        GL_TRIANGLES,
        quad_mesh.get_indices_count(),
        GL_UNSIGNED_INT,
        0,
        instances.size()
    );

    glEnable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);

    instances.clear();
}

} // namespace engine::renderer::ui
