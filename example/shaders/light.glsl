vec3 calc_ambient(float strength, vec3 light_color)
{
    return strength * light_color;
}

vec3 calc_diffused(vec3 normal, vec3 light_dir, vec3 light_color)
{
    return max(dot(normal, light_dir), 0.0) * light_color;
}

vec3 calc_specular(
    vec3 normal,
    vec3 light_dir,
    vec3 light_color,
    vec3 frag_pos,
    vec3 camera_pos,
    float shininess
)
{
    vec3 eye_dir = normalize(camera_pos - frag_pos);
    vec3 reflected_light = reflect(-normalize(light_dir), normal);

    float cosine = max(dot(eye_dir, reflected_light), 0.0);
    float strength = pow(cosine, 16);
    return shininess * strength * light_color.rgb;
}
