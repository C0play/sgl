#version 460 core
#extension GL_ARB_explicit_uniform_location : require

#define MAX_LIGHTS 16

struct Light {
    vec4 pos;
    vec4 color;
    float linear;
    float quadratic;
};

in vec3 vPos;
in vec3 vNormal;
in vec3 vMatColor;
in float vMatShininess;

uniform vec3 uCameraPos;
uniform int uLightCount;
uniform Light uLights[MAX_LIGHTS];

out vec4 FragColor;

vec3 calculate_light(Light light, vec3 normal) {
    float distance = length(vec3(light.pos) - vPos);

    vec3 light_dir;
    if (light.pos.w > 0.5)
        light_dir = normalize(-vec3(light.pos));
    else
        light_dir = normalize(vec3(light.pos) - vPos);

    float ambient_strength = 0.2;
    vec3 ambient = ambient_strength * vec3(light.color);

    vec3 diffused = vec3(max(dot(normal, light_dir), 0.0) * light.color);

    vec3 eye_dir = normalize(uCameraPos - vPos);
    vec3 reflected_light = reflect(-light_dir, normal);

    float cosine = max(dot(eye_dir, reflected_light), 0.0);
    float spec = pow(cosine, 16);
    vec3 specular = vMatShininess * spec * vec3(light.color);

    float attenuation = 1.0 / (1.0 + distance * (light.linear + distance * light.quadratic));

    return (ambient + diffused + specular) * attenuation * vMatColor;
}

void main()
{
    vec3 normal = normalize(vNormal);

    vec3 res = vec3(0.0);
    for (int i = 0; i < uLightCount; i++)
    {
        res += calculate_light(uLights[i], normal);
    }
    FragColor = vec4(res, 1.0);
}
