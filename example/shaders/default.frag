#include "example/shaders/dirlight.glsl"
#include "example/shaders/pointlight.glsl"
#include "example/shaders/spotlight.glsl"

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

void main()
{
    vec3 normal = normalize(vNormal);
    if (!gl_FrontFacing)
        normal = -normal;

    vec3 res = vec3(0.0f);

    for (int i = 0; i < uDirectionalLightCount; i++)
        res += calc_dirlight(uDirectionalLights[i], normal, vPos, uCameraPos, vMatShininess);

    for (int i = 0; i < uPointLightCount; i++)
        res += calc_pointlight(uPointLights[i], normal, vPos, uCameraPos, vMatShininess);

    for (int i = 0; i < uSpotLightCount; i++)
        res += calc_spotlight(uSpotLights[i], normal, vPos, uCameraPos, vMatShininess);

    FragColor = vec4(res * vMatColor.rgb, vMatColor.a);
}
