#pragma once

#include <glm/ext/matrix_float4x4.hpp>

namespace engine::renderer::vertex_attribute
{
inline constexpr unsigned int POSITION = 0;
inline constexpr unsigned int NORMAL = 1;
inline constexpr unsigned int TEX_COORD = 2;

inline constexpr unsigned int MODEL_MAT = 4;
inline constexpr unsigned int NORMAL_MAT = 8;
inline constexpr unsigned int MATERIAL_COLOR = 11;
inline constexpr unsigned int MATERIAL_SHININESS = 12;

inline constexpr unsigned int UI_COLOR = 8;
inline constexpr unsigned int UI_SIZE = 9;
inline constexpr unsigned int UI_RADIUS = 10;

static_assert(TEX_COORD < MODEL_MAT, "Attributes overlap");
} // namespace engine::renderer::vertex_attribute
