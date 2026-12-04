#version 460 core
#extension GL_ARB_explicit_uniform_location : require

#define MAX_LIGHTS 16

in vec3 vPos;
in vec3 vNormal;
in vec3 vMatColor;
in float vMatShininess;

layout(location = 10) uniform vec3 uCameraPos;
layout(location = 11) uniform int uLightCount;
layout(location = 12) uniform vec3 uLights[MAX_LIGHTS * 2];

out vec4 FragColor;

vec3 calculate_light(vec3 pos, vec3 color, vec3 normal) {
    float distance = length(pos - vPos);
    vec3 light_dir = normalize(pos - vPos);

    float ambient_strength = 0.2;
    vec3 ambient = ambient_strength * color;

    vec3 diffused = max(dot(normal, light_dir), 0.0) * color;

    vec3 eye_dir = normalize(uCameraPos - vPos);
    vec3 reflected_light = reflect(-light_dir, normal);

    float cosine = max(dot(eye_dir, reflected_light), 0.0);
    float spec = pow(cosine, 16);
    vec3 specular = vMatShininess * spec * color;

    float constant = 1.0;
    float linear = 0.007;
    float quadratic = 0.0002;
    float attenuation = 1.0 / (constant + distance * (linear + distance * quadratic));

    return (ambient + diffused + specular) * attenuation * vMatColor;
}

void main()
{
    vec3 normal = normalize(vNormal);

    vec3 res = vec3(0.0);
    for (int i = 0; i < uLightCount; i++)
    {
        res += calculate_light(
                uLights[i * 2], uLights[i * 2 + 1], normal);
    }
    FragColor = vec4(res, 1.0);
}
