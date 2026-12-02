#pragma once

#include <glm/ext/matrix_float4x4.hpp>

namespace engine::attrib
{
inline constexpr unsigned int POSITION = 0;
inline constexpr unsigned int NORMAL = 1;
inline constexpr unsigned int TEX_COORD = 2;

inline constexpr unsigned int MODEL_MAT = 8;
inline constexpr unsigned int NORMAL_MAT = 12;

static_assert(TEX_COORD < MODEL_MAT, "Attributes overlap");
} // namespace engine::attrib
