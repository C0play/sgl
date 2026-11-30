#version 460 core
#extension GL_ARB_explicit_uniform_location : require

in vec3 vColor;
out vec4 FragColor;

void main()
{
    FragColor = vec4(vColor, 1.0);
}
