#version 460 core
#extension GL_ARB_explicit_uniform_location : require

layout(location = 0) in vec3 aPos;
layout(location = 1) in mat4 aModel;

layout(location = 0) uniform float uTime;
layout(location = 1) uniform mat4 uViewProjection;

out vec3 vColor;

void main()
{
    gl_Position = uViewProjection * aModel * vec4(aPos, 1.0);

    vColor = aPos + vec3(0.5);
}
