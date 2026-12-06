#pragma once

#include "renderer/object/Mesh.hpp"

namespace engine::shape
{

Mesh make_cube(bool reverse_normals = false);

Mesh make_quad();

Mesh make_sphere(int stacks, int sectors, bool reverse_normals = false);

} // namespace engine::shape
