#pragma once

#include <glm/ext/vector_float2.hpp>
#include <glm/ext/vector_float3.hpp>
#include <vector>

namespace engine::asset
{

struct Vertex {
    glm::vec3 pos;
    glm::vec3 nrm = {0.0f, 0.0f, 0.0f};
    glm::vec2 tex = {0.0f, 0.0f};
};

class Mesh
{
  public:
    Mesh(const Mesh &) = delete;
    Mesh(Mesh &&);

    Mesh &operator=(const Mesh &) = delete;
    Mesh &operator=(Mesh &&);

    Mesh(const std::vector<Vertex> &vertices, const std::vector<unsigned int> &indices);
    ~Mesh();

    void bind() const;
    void unbind() const;

    size_t get_indices_count() const;

  private:
    unsigned int vbo = 0;
    unsigned int ebo = 0;
    unsigned int vao = 0;
    size_t indices_count = 0;
};

} // namespace engine::asset
