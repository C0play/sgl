struct DirectionalLight
{
    vec3 direction;

    vec3 color;
};

struct PointLight
{
    vec3 pos;

    vec3 color;
    float linear;
    float quadratic;
};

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

vec3 calc_ambient(float strength, vec3 light_color);
vec3 calc_diffused(vec3 normal, vec3 light_dir, vec3 light_color);
vec3 calc_specular(vec3 normal, vec3 light_dir, vec3 light_color);

vec3 calc_dirlight(DirectionalLight light, vec3 normal)
{
    vec3 ambient = calc_ambient(0.2, light.color);
    vec3 diffused = calc_diffused(normal, normalize(-light.direction), light.color);
    vec3 specular = calc_specular(normal, normalize(-light.direction), light.color);
    return (ambient + diffused + specular);
}

vec3 calc_pointlight(PointLight light, vec3 normal, vec3 frag_pos)
{
    vec3 ambient = calc_ambient(0.2, light.color);
    vec3 diffused = calc_diffused(normal, normalize(light.pos - frag_pos), light.color);
    vec3 specular = calc_specular(normal, normalize(light.pos - frag_pos), light.color);

    float distance = length(light.pos - frag_pos);
    float attenuation = 1.0 / (1.0 + distance * (light.linear + distance * light.quadratic));

    return (ambient + diffused + specular) * attenuation;
}

vec3 calc_spotlight(SpotLight light, vec3 normal, vec3 frag_pos)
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
        res = calc_pointlight(point_light, normal, frag_pos) * intensity;
    }
    return res;
}
