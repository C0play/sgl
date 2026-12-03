#version 460 core
#extension GL_ARB_explicit_uniform_location : require

#define MAX_LIGHTS 16

flat in int vInstanceID;

layout(location = 12) uniform vec3 uLights[MAX_LIGHTS * 2];

out vec4 FragColor;

void main()
{
    FragColor = vec4(uLights[vInstanceID * 2 + 1], 1.0);
}
