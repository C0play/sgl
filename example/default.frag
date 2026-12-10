#include "example/lights.glsl"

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

void main()
{
    vec3 normal = normalize(vNormal);
    if (!gl_FrontFacing)
        normal = -normal;

    vec3 res = vec3(0.0f);

    for (int i = 0; i < uDirectionalLightCount; i++)
        res += calc_dirlight(uDirectionalLights[i], normal);

    for (int i = 0; i < uPointLightCount; i++)
        res += calc_pointlight(uPointLights[i], normal, vPos);

    for (int i = 0; i < uSpotLightCount; i++)
        res += calc_spotlight(uSpotLights[i], normal, vPos);

    FragColor = vec4(res * vMatColor.rgb, vMatColor.a);
}
