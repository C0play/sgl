#include "Mesh.hpp"

#include <glm/gtc/type_ptr.hpp>
#include <utility>

Mesh::Mesh(const std::vector<GLfloat> &vertices, const std::vector<GLuint> &indices)
    : vertices(vertices), indices(indices)
{
}

Mesh::Mesh(std::vector<GLfloat> &&vertices, std::vector<GLuint> &&indices)
    : vertices(std::move(vertices)), indices(std::move(indices))
{
}

GLsizeiptr Mesh::get_vertices_size() { return vertices.size() * sizeof(GLfloat); }

GLsizeiptr Mesh::get_indices_size() { return indices.size() * sizeof(GLuint); }

GLfloat *Mesh::get_vertices() { return vertices.data(); }

GLuint *Mesh::get_indices() { return indices.data(); }
