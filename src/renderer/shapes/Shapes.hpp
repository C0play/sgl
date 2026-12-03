#pragma once

#include "renderer/mesh/Mesh.hpp"

namespace engine::shape
{

Mesh make_cube();

Mesh make_sphere(int stacks, int sectors);

} // namespace engine::shape
