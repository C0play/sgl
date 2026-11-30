#include "Mesh.hpp"
#include "Vertex.hpp"

#include <algorithm>
#include <cstddef>
#include <glm/gtc/type_ptr.hpp>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename T>
void copy_data(
    size_t offset, size_t stride, const std::vector<T> &source, std::vector<float> &destination
)
{
    for (const T &v : source)
    {
        std::copy(glm::value_ptr(v), glm::value_ptr(v) + T::length(), destination.begin() + offset);
        offset += stride;
    }
}

namespace engine
{
Mesh::Mesh(
    const std::vector<glm::vec3> &vert_cords,
    std::vector<unsigned int> indices,
    const std::vector<glm::vec2> &tex_cords,
    const std::vector<glm::vec3> &normals
)
    : indices(std::move(indices))
{
    set_attributes(vert_cords, tex_cords, normals);
}

const std::vector<VertexAttribute> &Mesh::get_attributes() const { return attributes; }

const std::vector<float> &Mesh::get_vertex_data() const { return vertex_data; }

const std::vector<unsigned int> &Mesh::get_index_data() const { return indices; }

void Mesh::set_attributes(
    const std::vector<glm::vec3> &vert_cords,
    const std::vector<glm::vec2> &tex_cords,
    const std::vector<glm::vec3> &normals
)
{
    attributes.reserve(ConfiguredAttributes);

    size_t stride = 0;
    if (!vert_cords.empty())
    {
        stride += vertex_bytes;
    }
    if (!tex_cords.empty())
    {
        stride += texture_bytes;
        if (tex_cords.size() != vert_cords.size())
            throw std::invalid_argument("All attribute vectors must be the same size.");
    }
    if (!normals.empty())
    {
        stride += normal_bytes;
        if (normals.size() != vert_cords.size())
            throw std::invalid_argument("All attribute vectors must be the same size.");
    }

    size_t vertex_count = vert_cords.size();
    vertex_data.resize((stride / sizeof(float)) * vertex_count);

    size_t offset = 0;
    add_attribute(PositionAttribute, vert_cords, stride, offset);
    add_attribute(TextureAttribute, tex_cords, stride, offset);
    add_attribute(NormalAttribute, normals, stride, offset);
}

template <typename T>
void Mesh::add_attribute(
    const Constatns &desc, const std::vector<T> &src, size_t stride, size_t &offset
)
{
    if (src.empty())
        return;

    attributes.emplace_back(desc, stride, offset);
    copy_data(offset / sizeof(float), stride / sizeof(float), src, vertex_data);
    offset += sizeof(T);
}
} // namespace engine
