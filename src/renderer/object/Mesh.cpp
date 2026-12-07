#include "Mesh.hpp"

#include "glad/gl.h"
#include <cstddef>
#include <utility>
#include <vector>

#include "renderer/Constants.hpp"

namespace engine::asset
{

Mesh::Mesh(const std::vector<Vertex> &vertices, const std::vector<unsigned int> &indices)
{
    indices_count = indices.size();

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);

    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(Vertex),
        vertices.data(),
        GL_STATIC_DRAW
    );

    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        indices.size() * sizeof(unsigned int),
        indices.data(),
        GL_STATIC_DRAW
    );

    glVertexAttribPointer(
        renderer::vertex_attribute::POSITION,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        (void *)offsetof(Vertex, pos)
    );
    glVertexAttribPointer(
        renderer::vertex_attribute::NORMAL,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        (void *)offsetof(Vertex, nrm)
    );
    glVertexAttribPointer(
        renderer::vertex_attribute::TEX_COORD,
        2,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        (void *)offsetof(Vertex, tex)
    );

    glEnableVertexAttribArray(renderer::vertex_attribute::POSITION);
    glEnableVertexAttribArray(renderer::vertex_attribute::NORMAL);
    glEnableVertexAttribArray(renderer::vertex_attribute::TEX_COORD);

    glBindVertexArray(0);
}

Mesh::~Mesh()
{
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    glDeleteBuffers(1, &ebo);
}

Mesh::Mesh(Mesh &&other)
    : vbo(std::exchange(other.vbo, 0)), ebo(std::exchange(other.ebo, 0)),
      vao(std::exchange(other.vao, 0)), indices_count(std::exchange(other.indices_count, 0))
{
}

Mesh &Mesh::operator=(Mesh &&other)
{
    if (this != &other)
    {
        glDeleteVertexArrays(1, &vao);
        glDeleteBuffers(1, &vbo);
        glDeleteBuffers(1, &ebo);

        vbo = std::exchange(other.vbo, 0);
        ebo = std::exchange(other.ebo, 0);
        vao = std::exchange(other.vao, 0);
        indices_count = std::exchange(other.indices_count, 0);
    }
    return *this;
}

void Mesh::bind() const { glBindVertexArray(vao); }

void Mesh::unbind() const { glBindVertexArray(0); }

size_t Mesh::get_indices_count() const { return indices_count; }

} // namespace engine::asset
