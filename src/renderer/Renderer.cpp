#include "Renderer.hpp"
#include "Object.hpp"
#include "renderer/mesh/Vertex.hpp"
#include <glm/ext/vector_float3.hpp>

void add_mat4_instance_attribute(int base_index);

namespace engine
{

int Renderer::add(
    const engine::Mesh &mesh,
    const engine::Shader &shader,
    const glm::mat4 &model,
    const glm::mat4 &normal
)
{
    return add(mesh, shader, std::vector<glm::mat4>{model}, std::vector<glm::mat4>{normal});
}

int Renderer::add(
    const engine::Mesh &mesh,
    const engine::Shader &shader,
    const std::vector<glm::mat4> &models,
    const std::vector<glm::mat4> &normals
)
{
    Object object = {
        .shader = shader,
        .instance_count = models.size(),
        .indices_count = mesh.get_index_data().size()
    };

    glGenVertexArrays(1, &object.vao);
    glBindVertexArray(object.vao);

    glGenBuffers(1, &object.vertex_vbo);
    glGenBuffers(1, &object.instance_vbo);
    glGenBuffers(1, &object.ebo);

    const std::vector<float> &vertices = mesh.get_vertex_data();
    glBindBuffer(GL_ARRAY_BUFFER, object.vertex_vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    for (const VertexAttribute &attrib : mesh.get_attributes())
    {
        glVertexAttribPointer(
            attrib.index,
            attrib.size,
            attrib.type,
            attrib.normalized,
            attrib.stride,
            (void *)attrib.offset
        );
        glEnableVertexAttribArray(attrib.index);
    }

    glBindBuffer(GL_ARRAY_BUFFER, object.instance_vbo);
    glBufferData(GL_ARRAY_BUFFER, models.size() * sizeof(glm::mat4), models.data(), GL_STATIC_DRAW);
    add_mat4_instance_attribute(ConfiguredAttributes);

    glBufferData(
        GL_ARRAY_BUFFER,
        normals.size() * sizeof(glm::mat4),
        normals.data(),
        GL_STATIC_DRAW
    );
    add_mat4_instance_attribute(ConfiguredAttributes + 4);

    const std::vector<unsigned int> &indices = mesh.get_index_data();
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, object.ebo);
    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        indices.size() * sizeof(unsigned int),
        indices.data(),
        GL_STATIC_DRAW
    );

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    objects.push_back(object);

    return objects.size() - 1;
}

void Renderer::draw()
{
    for (auto &object : objects)
    {
        object.shader.use();
        glBindVertexArray(object.vao);

        glDrawElementsInstanced(
            GL_TRIANGLES,
            object.indices_count,
            GL_UNSIGNED_INT,
            0,
            object.instance_count
        );
    }

    glBindVertexArray(0);
}

void Renderer::set_uniforms(
    int object_id, const std::vector<std::function<void(const Shader &)>> &uniforms
)
{
    const auto &object = objects[object_id];
    for (const auto &uniform_fn : uniforms)
        uniform_fn(object.shader);
}

} // namespace engine

void add_mat4_instance_attribute(int base_index)
{
    for (int i = 0; i < 4; i++)
    {
        int index = base_index + i;

        glEnableVertexAttribArray(index);
        glVertexAttribPointer(
            index,
            4,
            GL_FLOAT,
            GL_FALSE,
            sizeof(glm::mat4),
            (void *)(i * sizeof(glm::vec4))
        );
        glVertexAttribDivisor(index, 1);
    }
}
