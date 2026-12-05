#version 460 core
#extension GL_ARB_explicit_uniform_location : require

#define MAX_LIGHTS 16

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

in vec3 vPos;
in vec3 vNormal;
in vec4 vMatColor;
in float vMatShininess;

uniform vec3 uCameraPos;

uniform int uDirectionalLightCount;
uniform DirectionalLight uDirectionalLights[MAX_LIGHTS];

uniform int uPointLightCount;
uniform PointLight uPointLights[MAX_LIGHTS];

uniform int uSpotLightCount;
uniform SpotLight uSpotLights[MAX_LIGHTS];

out vec4 FragColor;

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

vec3 calc_pointlight(PointLight light, vec3 normal)
{
    vec3 ambient = calc_ambient(0.2, light.color);
    vec3 diffused = calc_diffused(normal, normalize(light.pos - vPos), light.color);
    vec3 specular = calc_specular(normal, normalize(light.pos - vPos), light.color);

    float distance = length(light.pos - vPos);
    float attenuation = 1.0 / (1.0 + distance * (light.linear + distance * light.quadratic));

    return (ambient + diffused + specular) * attenuation;
}

vec3 calc_spotlight(SpotLight light, vec3 normal)
{
    vec3 light_dir = normalize(vPos - light.pos);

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
        res = calc_pointlight(point_light, normal) * intensity;
    }
    return res;
}

void main()
{
    vec3 normal = normalize(vNormal);
    if (!gl_FrontFacing)
        normal = -normal;

    vec3 res = vec3(0.0f);

    for (int i = 0; i < uDirectionalLightCount; i++)
        res += calc_dirlight(uDirectionalLights[i], normal);

    for (int i = 0; i < uPointLightCount; i++)
        res += calc_pointlight(uPointLights[i], normal);

    for (int i = 0; i < uSpotLightCount; i++)
        res += calc_spotlight(uSpotLights[i], normal);

    FragColor = vec4(res * vMatColor.rgb, vMatColor.a);
}

vec3 calc_ambient(float strength, vec3 light_color)
{
    return strength * light_color;
}

vec3 calc_diffused(vec3 normal, vec3 light_dir, vec3 light_color)
{
    return max(dot(normal, light_dir), 0.0) * light_color;
}

vec3 calc_specular(vec3 normal, vec3 light_dir, vec3 light_color)
{
    vec3 eye_dir = normalize(uCameraPos - vPos);
    vec3 reflected_light = reflect(-normalize(light_dir), normal);

    float cosine = max(dot(eye_dir, reflected_light), 0.0);
    float strength = pow(cosine, 16);
    return vMatShininess * strength * light_color.rgb;
}
