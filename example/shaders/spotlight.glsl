#include "example/shaders/pointlight.glsl"

struct SpotLight
{
    vec3 pos;
    vec3 direction;

    vec3 color;
    float linear;
    float quadratic;
    float inner_cutoff;
    float outer_cutoff;
};

vec3 calc_spotlight(SpotLight light, vec3 normal, vec3 frag_pos, vec3 camera_pos, float shininess)
{
    vec3 light_dir = normalize(frag_pos - light.pos);

    float theta = dot(light_dir, normalize(light.direction));
    float epsilon = light.inner_cutoff - light.outer_cutoff;
    float intensity = clamp((theta - light.outer_cutoff) / epsilon, 0.0, 1.0);

    vec3 res = vec3(0.0f);
    if (theta > light.outer_cutoff)
    {
        PointLight point_light = {
                light.pos,
                light.color,
                light.linear,
                light.quadratic
            };
        res = calc_pointlight(point_light, normal, frag_pos, camera_pos, shininess) * intensity;
    }
    return res;
}
