#version 460 core
#extension GL_ARB_explicit_uniform_location : require

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoord;
layout(location = 8) in mat4 aModelMat;
layout(location = 12) in mat4 aNormalMat;

layout(location = 0) uniform float uTime;
layout(location = 1) uniform mat4 uViewProjectionMatrix;

out vec3 vPos;
out vec3 vNormal;
flat out int vInstanceID;

void main()
{
    vec4 world = aModelMat * vec4(aPos, 1.0);
    gl_Position = uViewProjectionMatrix * world;

    vPos = vec3(world);
    vNormal = mat3(aNormalMat) * aNormal;
    vInstanceID = gl_InstanceID;
}
