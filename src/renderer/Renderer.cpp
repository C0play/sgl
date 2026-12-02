#include <algorithm>
#include <tuple>

#include "Constants.hpp"
#include "Renderer.hpp"

namespace
{

void add_mat4_attribute()
{
    for (unsigned int i = 0; i < 4; ++i)
    {
        unsigned int loc = engine::attrib::MODEL_MAT + i;
        glEnableVertexAttribArray(loc);
        glVertexAttribPointer(
            loc,
            4,
            GL_FLOAT,
            GL_FALSE,
            sizeof(glm::mat4),
            (void *)(sizeof(glm::vec4) * i)
        );
        glVertexAttribDivisor(loc, 1);
    }
}

} // namespace

namespace engine
{

Renderer::Renderer() { glGenBuffers(1, &instance_vbo); }
Renderer::~Renderer() { glDeleteBuffers(1, &instance_vbo); }

void Renderer::submit(const Mesh &mesh, const Material &material, const glm::mat4 &model)
{
    requests.push_back({.mesh = &mesh, .material = &material, .model = model});
}

void Renderer::draw(const FrameContext &context)
{
    if (requests.empty())
        return;

    sort_requests();

    RenderRequest *prev = &requests[0];

    for (RenderRequest &req : requests)
    {
        if (req.mesh == prev->mesh and req.material == prev->material)
        {
            models.emplace_back(std::move(req.model));
        }
        else
        {
            draw_batch(*prev, context);
            models.clear();

            models.emplace_back(std::move(req.model));
        }
        prev = &req;
    }
    draw_batch(*prev, context);
    requests.clear();
    models.clear();
}

void Renderer::sort_requests()
{
    std::sort(requests.begin(), requests.end(), [](const RenderRequest &a, const RenderRequest &b) {
        return std::tie(a.material->shader, a.material, a.mesh) <
               std::tie(b.material->shader, b.material, b.mesh);
    });
}

void Renderer::draw_batch(const RenderRequest &req, const FrameContext &context)
{
    req.mesh->bind();

    glBindBuffer(GL_ARRAY_BUFFER, instance_vbo);
    glBufferData(GL_ARRAY_BUFFER, models.size() * sizeof(glm::mat4), models.data(), GL_STREAM_DRAW);
    add_mat4_attribute();

    req.material->shader->use();
    req.material->shader->set_float(0, context.time);
    req.material->shader->set_mat4(1, context.view_projection);
    req.material->shader->set_vec3(10, context.light_pos);
    req.material->shader->set_vec3(11, context.light_color);

    glDrawElementsInstanced(
        GL_TRIANGLES,
        req.mesh->get_indices_count(),
        GL_UNSIGNED_INT,
        0,
        models.size()
    );
}

} // namespace engine
