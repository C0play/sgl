#include "example/shaders/light.glsl"

struct DirectionalLight
{
    vec3 direction;

    vec3 color;
};

vec3 calc_dirlight(
    DirectionalLight light, vec3 normal, vec3 frag_pos, vec3 camera_pos, float shininess
)
{
    vec3 light_dir = normalize(-light.direction);
    vec3 ambient = calc_ambient(0.2, light.color);
    vec3 diffused = calc_diffused(normal, light_dir, light.color);
    vec3 specular = calc_specular(normal, light_dir, light.color, frag_pos, camera_pos, shininess);
    return ambient + diffused + specular;
}
