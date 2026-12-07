#pragma once

#include "renderer/object/Mesh.hpp"

namespace engine::asset::shape
{

asset::Mesh make_cube(bool reverse_normals = false);

asset::Mesh make_quad();

asset::Mesh make_sphere(int stacks, int sectors, bool reverse_normals = false);

} // namespace engine::asset::shape
