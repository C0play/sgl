#version 460 core
#extension GL_ARB_explicit_uniform_location : require

layout(location = 0) in vec3 aPos;
layout(location = 2) in vec3 aNormal;
layout(location = 3) in mat4 aModel;

layout(location = 0) uniform float uTime;
layout(location = 1) uniform mat4 uViewProjection;

out vec3 vPos;
out vec3 vNormal;

void main()
{
    vec4 world = aModel * vec4(aPos, 1.0);
    gl_Position = uViewProjection * world;

    vPos = vec3(world);
    vNormal = aNormal;
}
