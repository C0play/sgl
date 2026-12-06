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
    const engine::Shader &shader, const std::string &pref, const engine::DirectionalLight &light
)
{
    shader.set_vec3(pref + "direction", light.direction);
    shader.set_vec3(pref + "color", light.color);
}

void set_light(
    const engine::Shader &shader, const std::string &pref, const engine::PointLight &light
)
{
    shader.set_vec3(pref + "pos", light.pos);
    shader.set_vec3(pref + "color", light.color);
    shader.set_float(pref + "linear", light.linear);
    shader.set_float(pref + "quadratic", light.quadratic);
}

void set_light(
    const engine::Shader &shader, const std::string &pref, const engine::SpotLight &light
)
{
    shader.set_vec3(pref + "pos", light.pos);
    shader.set_vec3(pref + "direction", light.direction);
    shader.set_vec3(pref + "color", light.color);
    shader.set_float(pref + "linear", light.linear);
    shader.set_float(pref + "quadratic", light.quadratic);
    shader.set_float(pref + "inner_cutoff", light.inner_cutoff);
    shader.set_float(pref + "outer_cutoff", light.outer_cutoff);
}

template <typename T>
void set_lights(
    const engine::Shader &shader,
    const std::string &uniform_array_name,
    const std::string &uniform_count_name,
    const std::vector<T> &lights
)
{
    shader.set_int(std::string(uniform_count_name), static_cast<int>(lights.size()));
    for (size_t i = 0; i < lights.size(); ++i)
        set_light(shader, std::format("{}[{}].", uniform_array_name, i), lights[i]);
}

} // namespace

namespace engine
{

Renderer3D::Renderer3D() { glGenBuffers(1, &instance_vbo); }
Renderer3D::~Renderer3D() { glDeleteBuffers(1, &instance_vbo); }

void Renderer3D::submit(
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

void Renderer3D::draw(const FrameContext3D &context)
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

void Renderer3D::sort_opaque_requests()
{
    std::sort(
        opaque_requests.begin(),
        opaque_requests.end(),
        [](const RenderRequest3D &a, const RenderRequest3D &b) {
            return std::tie(a.material->double_sided, a.shader, a.mesh) <
                   std::tie(b.material->double_sided, b.shader, b.mesh);
        }
    );
}

void Renderer3D::sort_transparent_requests(const FrameContext3D &context)
{
    const glm::vec3 &camera_pos = context.camera_pos;
    std::sort(
        transparent_requests.begin(),
        transparent_requests.end(),
        [&camera_pos](const RenderRequest3D &a, const RenderRequest3D &b) {
            glm::vec3 da = glm::vec3(a.model[3]) - camera_pos;
            glm::vec3 db = glm::vec3(b.model[3]) - camera_pos;
            return glm::dot(da, da) > glm::dot(db, db);
        }
    );
}

void Renderer3D::process_requests(
    const FrameContext3D &context, std::vector<RenderRequest3D> &requests
)
{
    if (requests.empty())
        return;

    RenderRequest3D *prev = &requests[0];

    for (RenderRequest3D &req : requests)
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

void Renderer3D::draw_batch(const RenderRequest3D &req, const FrameContext3D &context)
{

    req.mesh->bind();

    if (req.material->double_sided)
        glDisable(GL_CULL_FACE);
    else
        glEnable(GL_CULL_FACE);

    glBindBuffer(GL_ARRAY_BUFFER, instance_vbo);
    glBufferData(
        GL_ARRAY_BUFFER,
        instances.size() * sizeof(InstanceData3D),
        instances.data(),
        GL_STREAM_DRAW
    );

    set_mat_attribute(
        attrib::MODEL_MAT,
        4,
        sizeof(InstanceData3D),
        offsetof(InstanceData3D, model)
    );
    set_mat_attribute(
        attrib::NORMAL_MAT,
        3,
        sizeof(InstanceData3D),
        offsetof(InstanceData3D, normal)
    );
    set_vec_attribute(
        attrib::MATERIAL_COLOR,
        4,
        sizeof(InstanceData3D),
        offsetof(InstanceData3D, color)
    );
    set_vec_attribute(
        attrib::MATERIAL_SHININESS,
        1,
        sizeof(InstanceData3D),
        offsetof(InstanceData3D, shininess)
    );

    req.shader->use();
    req.shader->set_float("uTime", context.time);
    req.shader->set_mat4("uViewProjectionMatrix", context.view_projection);
    req.shader->set_vec3("uCameraPos", context.camera_pos);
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

RendererUI::RendererUI(const Shader &shader) : shader(&shader) { glGenBuffers(1, &instance_vbo); }
RendererUI::~RendererUI() { glDeleteBuffers(1, &instance_vbo); }

void RendererUI::submit(
    UIElement::RectangleRoundedType,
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

void RendererUI::submit(
    UIElement::RectangleType, const glm::vec2 &pos, const glm::vec2 &size, const glm::vec4 &color
)
{
    submit(UIElement::RectangleRounded, pos, size, 0.0f, color);
}

void RendererUI::submit(
    UIElement::CircleType, const glm::vec2 &center, float radius, const glm::vec4 &color
)
{
    const glm::vec2 size(2.0f * radius);
    submit(UIElement::RectangleRounded, center - glm::vec2(radius), size, radius, color);
}

void RendererUI::draw(float viewport_width, float viewport_height)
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
        instances.size() * sizeof(InstanceDataUI),
        instances.data(),
        GL_STREAM_DRAW
    );

    set_mat_attribute(
        attrib::MODEL_MAT,
        4,
        sizeof(InstanceDataUI),
        offsetof(InstanceDataUI, model)
    );
    set_vec_attribute(attrib::UI_COLOR, 4, sizeof(InstanceDataUI), offsetof(InstanceDataUI, color));
    set_vec_attribute(attrib::UI_SIZE, 2, sizeof(InstanceDataUI), offsetof(InstanceDataUI, size));
    set_vec_attribute(
        attrib::UI_RADIUS,
        1,
        sizeof(InstanceDataUI),
        offsetof(InstanceDataUI, corner_radius)
    );

    shader->use();
    shader->set_mat4("uProjectionMatrix", glm::ortho(0.0f, viewport_width, viewport_height, 0.0f));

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

} // namespace engine
