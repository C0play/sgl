#version 460 core
#extension GL_ARB_explicit_uniform_location : require

#define MAX_LIGHTS 16

in vec4 vMatColor;

out vec4 FragColor;

void main()
{
    FragColor = vMatColor;
}
