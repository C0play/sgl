#pragma once

#include <cstddef>
#include <glm/ext/vector_float2.hpp>
#include <glm/ext/vector_float3.hpp>
#include <vector>

#include "Vertex.hpp"

namespace engine
{

class Mesh
{
  public:
    Mesh(
        const std::vector<glm::vec3> &vert_cords,
        std::vector<unsigned int> indices,
        const std::vector<glm::vec2> &tex_cords = {},
        const std::vector<glm::vec3> &normals = {}
    );

    const std::vector<VertexAttribute> &get_attributes() const;
    const std::vector<float> &get_vertex_data() const;
    const std::vector<unsigned int> &get_index_data() const;

  private:
    std::vector<float> vertex_data;
    std::vector<unsigned int> indices;
    std::vector<VertexAttribute> attributes;

    void set_attributes(
        const std::vector<glm::vec3> &vert_cords,
        const std::vector<glm::vec2> &tex_cords,
        const std::vector<glm::vec3> &normals
    );

    template <typename T>
    void
    add_attribute(const Constatns &desc, const std::vector<T> &src, size_t stride, size_t &offset);
};
} // namespace engine
