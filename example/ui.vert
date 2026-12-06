#version 460 core
#extension GL_ARB_explicit_uniform_location : require

layout(location = 0) in vec3 aPos;
layout(location = 2) in vec2 aTexCoord;
layout(location = 4) in mat4 aModelMat;
layout(location = 8) in vec4 aColor;
layout(location = 9) in vec2 aSize;
layout(location = 10) in float aRadius;

uniform mat4 uProjectionMatrix;

out vec2 vLocalPos;
flat out vec4 vColor;
flat out vec2 vSize;
flat out float vRadius;

void main()
{
    gl_Position = uProjectionMatrix * aModelMat * vec4(aPos, 1.0);

    vLocalPos = aTexCoord * aSize;
    vColor = aColor;
    vSize = aSize;
    vRadius = aRadius;
}
