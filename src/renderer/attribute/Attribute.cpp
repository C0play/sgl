#include "Attribute.hpp"

namespace attribute
{

// Scalars
Attribute::Attribute(float) : size(sizeof(float)), type(GL_FLOAT), element_count(1) {}

Attribute::Attribute(double) : size(sizeof(double)), type(GL_DOUBLE), element_count(1) {}

Attribute::Attribute(int) : size(sizeof(int)), type(GL_INT), element_count(1) {}

Attribute::Attribute(unsigned int)
    : size(sizeof(unsigned int)), type(GL_UNSIGNED_INT), element_count(1)
{
}

Attribute::Attribute(short) : size(sizeof(short)), type(GL_SHORT), element_count(1) {}

Attribute::Attribute(unsigned short)
    : size(sizeof(unsigned short)), type(GL_UNSIGNED_SHORT), element_count(1)
{
}

Attribute::Attribute(signed char) : size(sizeof(signed char)), type(GL_BYTE), element_count(1) {}

Attribute::Attribute(unsigned char)
    : size(sizeof(unsigned char)), type(GL_UNSIGNED_BYTE), element_count(1)
{
}

// Float vectors
Attribute::Attribute(const glm::vec2 &) : size(sizeof(glm::vec2)), type(GL_FLOAT), element_count(2)
{
}

Attribute::Attribute(const glm::vec3 &) : size(sizeof(glm::vec3)), type(GL_FLOAT), element_count(3)
{
}

Attribute::Attribute(const glm::vec4 &) : size(sizeof(glm::vec4)), type(GL_FLOAT), element_count(4)
{
}

// Double vectors
Attribute::Attribute(const glm::dvec2 &)
    : size(sizeof(glm::dvec2)), type(GL_DOUBLE), element_count(2)
{
}

Attribute::Attribute(const glm::dvec3 &)
    : size(sizeof(glm::dvec3)), type(GL_DOUBLE), element_count(3)
{
}

Attribute::Attribute(const glm::dvec4 &)
    : size(sizeof(glm::dvec4)), type(GL_DOUBLE), element_count(4)
{
}

// Int vectors
Attribute::Attribute(const glm::ivec2 &) : size(sizeof(glm::ivec2)), type(GL_INT), element_count(2)
{
}

Attribute::Attribute(const glm::ivec3 &) : size(sizeof(glm::ivec3)), type(GL_INT), element_count(3)
{
}

Attribute::Attribute(const glm::ivec4 &) : size(sizeof(glm::ivec4)), type(GL_INT), element_count(4)
{
}

// Unsigned int vectors
Attribute::Attribute(const glm::uvec2 &)
    : size(sizeof(glm::uvec2)), type(GL_UNSIGNED_INT), element_count(2)
{
}

Attribute::Attribute(const glm::uvec3 &)
    : size(sizeof(glm::uvec3)), type(GL_UNSIGNED_INT), element_count(3)
{
}

Attribute::Attribute(const glm::uvec4 &)
    : size(sizeof(glm::uvec4)), type(GL_UNSIGNED_INT), element_count(4)
{
}

} // namespace attribute
