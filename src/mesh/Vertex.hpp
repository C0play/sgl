#pragma once

#include "../../libs/glad/gl.h"
#include <cstddef>

const int vertex_size = 3;
const int texture_size = 2;
const int normal_size = 3;

constexpr size_t vertex_bytes = vertex_size * sizeof(float);
constexpr size_t texture_bytes = texture_size * sizeof(float);
constexpr size_t normal_bytes = normal_size * sizeof(float);

const int ConfiguredAttributes = 3;

enum VertexLayout
{
    Position = 0,
    Texture = 1,
    Normal = 2,
};

struct Constatns
{
    int index;
    int size;
    GLenum type = GL_FLOAT;
    bool normalized = GL_FALSE;
};

struct VertexAttribute : Constatns
{
    VertexAttribute(const Constatns &attribs, size_t stride, size_t offset)
        : Constatns(attribs), stride(stride), offset(offset) {};

    size_t offset;
    size_t stride;
};

const Constatns PositionAttribute = {
    .index = Position,
    .size = vertex_size,
};

const Constatns TextureAttribute = {
    .index = Texture,
    .size = texture_size,
};

const Constatns NormalAttribute = {
    .index = Normal,
    .size = normal_size,
};
