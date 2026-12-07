#include "Shapes.hpp"
#include "renderer/object/Mesh.hpp"

#include <cmath>
#include <glm/ext/quaternion_geometric.hpp>
#include <glm/ext/scalar_constants.hpp>
#include <glm/geometric.hpp>
#include <utility>
#include <vector>

namespace
{

void push_triangle(
    std::vector<unsigned int> &indices, unsigned int a, unsigned int b, unsigned int c, bool reverse
)
{
    if (reverse)
    {
        std::swap(b, c);
    }
    indices.push_back(a);
    indices.push_back(b);
    indices.push_back(c);
}

} // namespace

namespace engine::asset::shape
{

asset::Mesh make_cube(bool reverse_normals)
{
    std::vector<asset::Vertex> vertices;
    vertices.reserve(24);

    std::vector<unsigned int> indices;
    indices.reserve(36);

    const float normal_sign = reverse_normals ? -1.0f : 1.0f;
    const std::vector<glm::vec2> corners = {
        {0.0f, 0.0f},
        {1.0f, 0.0f},
        {1.0f, 1.0f},
        {0.0f, 1.0f},
    };

    for (int axis = 0; axis < 3; ++axis)
    {
        for (float sign : {-1.0f, 1.0f})
        {
            glm::vec3 face_normal(0.0f);
            face_normal[axis] = sign;

            glm::vec3 up = (axis == 1) ? glm::vec3(0.0f, 0.0f, -sign) : glm::vec3(0.0f, 1.0f, 0.0f);
            glm::vec3 right = glm::cross(up, face_normal);

            const int base = vertices.size();

            for (const glm::vec2 &uv : corners)
            {
                const float u = uv.x - 0.5f;
                const float v = uv.y - 0.5f;
                vertices.push_back({
                    .pos = 0.5f * face_normal + u * right + v * up,
                    .nrm = normal_sign * face_normal,
                    .tex = uv,
                });
            }

            push_triangle(indices, base, base + 1, base + 2, reverse_normals);
            push_triangle(indices, base + 2, base + 3, base, reverse_normals);
        }
    }

    return asset::Mesh(vertices, indices);
}

asset::Mesh make_quad()
{
    std::vector<asset::Vertex> vertices;
    vertices.reserve(4);

    std::vector<unsigned int> indices;
    indices.reserve(6);

    vertices.push_back({.pos = {0.0f, 0.0f, 0.0f}, .nrm = {0.0f, 0.0f, 1.0f}, .tex = {0.0f, 0.0f}});
    vertices.push_back({.pos = {1.0f, 0.0f, 0.0f}, .nrm = {0.0f, 0.0f, 1.0f}, .tex = {1.0f, 0.0f}});
    vertices.push_back({.pos = {1.0f, 1.0f, 0.0f}, .nrm = {0.0f, 0.0f, 1.0f}, .tex = {1.0f, 1.0f}});
    vertices.push_back({.pos = {0.0f, 1.0f, 0.0f}, .nrm = {0.0f, 0.0f, 1.0f}, .tex = {0.0f, 1.0f}});

    push_triangle(indices, 0, 1, 2, false);
    push_triangle(indices, 2, 3, 0, false);

    return asset::Mesh(vertices, indices);
}

asset::Mesh make_sphere(int stacks, int sectors, bool reverse_normals)
{
    std::vector<asset::Vertex> vertices;
    vertices.reserve((stacks + 1) * (sectors + 1) * 3);

    const float radius = 1.0;
    const float normal_sign = reverse_normals ? -1.0f : 1.0f;
    const float pi = glm::pi<float>();
    const float sector_step = 2.0f * pi / (float)(sectors);
    const float stack_step = pi / (float)(stacks);

    for (int i = 0; i <= stacks; i++)
    {
        float stack_angle = pi / 2.0f - (float)(i)*stack_step;
        float xy = radius * std::cos(stack_angle);
        float z = radius * std::sin(stack_angle);

        for (int j = 0; j <= sectors; j++)
        {
            float sector_angle = (float)(j)*sector_step;

            float x = xy * std::cos(sector_angle);
            float y = xy * std::sin(sector_angle);

            vertices.push_back({.pos = {x, z, -y}, .nrm = normal_sign * glm::vec3{x, z, -y}});
        }
    }

    std::vector<unsigned int> indices;
    indices.reserve((stacks - 1) * sectors * 6);
    //  k1--k1+1
    //  |  / |
    //  | /  |
    //  k2--k2+1
    unsigned int k1, k2;
    for (int i = 0; i < stacks; i++)
    {
        k1 = i * (sectors + 1); // beginning of current stack
        k2 = k1 + sectors + 1;  // beginning of next stack

        for (int j = 0; j < sectors; j++, k1++, k2++)
        {
            // 2 triangles per sector excluding first and last stacks.
            if (i != 0)
            {
                push_triangle(indices, k1, k2, k1 + 1, reverse_normals);
            }

            if (i != (stacks - 1))
            {
                push_triangle(indices, k1 + 1, k2, k2 + 1, reverse_normals);
            }
        }
    }

    return asset::Mesh(vertices, indices);
}

} // namespace engine::asset::shape
