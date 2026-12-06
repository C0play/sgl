#version 460 core
#extension GL_ARB_explicit_uniform_location : require

in vec2 vLocalPos;
flat in vec4 vColor;
flat in vec2 vSize;
flat in float vRadius;

out vec4 FragColor;

void main()
{
    vec2 half_size = vSize * 0.5;
    float radius = min(vRadius, min(half_size.x, half_size.y));

    vec2 pos_from_center = abs(vLocalPos - half_size);
    vec2 corner_circle_center = half_size - vec2(radius);
    vec2 offset_from_circle = pos_from_center - corner_circle_center;

    if (offset_from_circle.x > 0.0 && offset_from_circle.y > 0.0)
    {
        if (length(offset_from_circle) > radius)
            discard;
    }

    FragColor = vColor;
}
