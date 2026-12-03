#version 460 core
#extension GL_ARB_explicit_uniform_location : require

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoord;
layout(location = 4) in mat4 aModelMat;
layout(location = 8) in mat3 aNormalMat;
layout(location = 11) in vec3 aMaterialColor;
layout(location = 12) in float aMaterialShininess;

layout(location = 0) uniform float uTime;
layout(location = 1) uniform mat4 uViewProjectionMatrix;

out vec3 vPos;
out vec3 vNormal;
flat out int vInstanceID;
out vec3 vMatColor;
out float vMatShininess;

void main()
{
    vec4 world = aModelMat * vec4(aPos, 1.0);
    gl_Position = uViewProjectionMatrix * world;

    vPos = vec3(world);
    vNormal = aNormalMat * aNormal;
    vInstanceID = gl_InstanceID;
    vMatColor = aMaterialColor;
    vMatShininess = aMaterialShininess;
}
