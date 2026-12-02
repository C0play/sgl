#version 460 core
#extension GL_ARB_explicit_uniform_location : require

in vec3 vPos;
in vec3 vNormal;

layout(location = 10) uniform vec3 uLightPos;
layout(location = 11) uniform vec3 uLightColor;
layout(location = 12) uniform vec3 uCameraPos;

out vec4 FragColor;

void main()
{
    vec3 color = vec3(0.51, 0.35, 1.0);

    vec3 normal = normalize(vNormal);
    vec3 light = normalize(uLightPos - vPos);

    float ambient_strength = 0.2;
    vec3 ambient = ambient_strength * uLightColor;

    vec3 diffused = max(dot(normal, light), 0.0) * uLightColor;

    vec3 eye_dir = normalize(uCameraPos - vPos);
    vec3 reflected_light = reflect(-light, vNormal);

    float spec = pow(max(dot(eye_dir, reflected_light), 0.0), 16);
    vec3 specular = 0.5f * spec * uLightColor;

    vec3 res = (ambient + diffused + specular) * color;
    FragColor = vec4(res, 1.0);
}
