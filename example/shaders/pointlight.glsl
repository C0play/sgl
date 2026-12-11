#include "example/shaders/light.glsl"

struct PointLight
{
    vec3 pos;

    vec3 color;
    float linear;
    float quadratic;
};

vec3 calc_pointlight(PointLight light, vec3 normal, vec3 frag_pos, vec3 camera_pos, float shininess)
{
    vec3 light_dir = normalize(light.pos - frag_pos);
    vec3 ambient = calc_ambient(0.2, light.color);
    vec3 diffused = calc_diffused(normal, light_dir, light.color);
    vec3 specular = calc_specular(normal, light_dir, light.color, frag_pos, camera_pos, shininess);

    float distance = length(light.pos - frag_pos);
    float attenuation = 1.0 / (1.0 + distance * (light.linear + distance * light.quadratic));

    return (ambient + diffused + specular) * attenuation;
}
