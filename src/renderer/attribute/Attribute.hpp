#pragma once

#include "glad/gl.h"
#include <glm/glm.hpp>
#include <vector>

namespace attribute
{

class Attribute
{
  public:
    Attribute(float);
    Attribute(double);
    Attribute(int);
    Attribute(unsigned int);
    Attribute(short);
    Attribute(unsigned short);
    Attribute(signed char);
    Attribute(unsigned char);

    Attribute(const glm::vec2 &);
    Attribute(const glm::vec3 &);
    Attribute(const glm::vec4 &);

    Attribute(const glm::dvec2 &);
    Attribute(const glm::dvec3 &);
    Attribute(const glm::dvec4 &);

    Attribute(const glm::ivec2 &);
    Attribute(const glm::ivec3 &);
    Attribute(const glm::ivec4 &);

    Attribute(const glm::uvec2 &);
    Attribute(const glm::uvec3 &);
    Attribute(const glm::uvec4 &);

  private:
    GLsizei size;
    GLenum type;
    GLint element_count;
    GLint column_count = 1;
};

class Config
{
  public:
    const Config &add(const Attribute &attrib);

  private:
    std::vector<unsigned int> offset;
    std::vector<unsigned int> size;
};
} // namespace attribute
