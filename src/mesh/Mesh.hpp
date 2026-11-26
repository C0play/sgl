#pragma once

#include <GL/gl.h>
#include <glm/ext/vector_float3.hpp>
#include <vector>

class Mesh
{
  public:
    Mesh(const std::vector<GLfloat> &vertices, const std::vector<GLuint> &indices);
    Mesh(std::vector<GLfloat> &&vertices, std::vector<GLuint> &&indices);

    GLsizeiptr get_vertices_size();
    GLsizeiptr get_indices_size();

    GLfloat *get_vertices();
    GLuint *get_indices();

  private:
    std::vector<GLfloat> vertices;
    std::vector<GLuint> indices;
};
