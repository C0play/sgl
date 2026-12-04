#version 460 core
#extension GL_ARB_explicit_uniform_location : require

#define MAX_LIGHTS 16

in vec3 vMatColor;

out vec4 FragColor;

void main()
{
    FragColor = vec4(vMatColor, 1.0);
}
