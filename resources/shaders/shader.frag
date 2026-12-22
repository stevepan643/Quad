#version 330 core

in vec2 vUV;
in vec3 vWorldPos;
in vec3 vWorldNormal;

out vec4 FragColor;

uniform vec3 u_cameraPos;
uniform vec3 u_lightPos;

uniform vec3  u_baseColor;
uniform float u_alpha;

uniform sampler2D u_albedoMap;
uniform sampler2D u_specularMap;

// ---------------------------------------------------------------------------
// Hard-coded lights.
// The floor spans z = -44.171 +/- 46.306, so the key light sits above the
// scene center. The fill light comes from the spawn side (+z) so faces at the
// start of the level are not left black.
// ---------------------------------------------------------------------------
const vec3  LIGHT_COLOR    = vec3(1.0, 0.95, 0.88);
const float LIGHT_INTENSITY = 0.3;

const vec3  SKY_AMBIENT    = vec3(1.50, 1.53, 1.58);
const vec3  GROUND_AMBIENT = vec3(0.54, 0.53, 0.53);

const float SHININESS          = 16.0;
const float SPECULAR_STRENGTH  = 3.0;

vec3 blinnPhong(vec3 N, vec3 V, vec3 L, vec3 lightColor,
                vec3 diffuseColor, vec3 specularMask)
{
    float NdotL = max(dot(N, L), 0.0);
    vec3 H = normalize(L + V);
    float specular = pow(max(dot(N, H), 0.0), SHININESS);

    vec3 diffuse  = diffuseColor * lightColor * NdotL;
    vec3 specularLight = specularMask * SPECULAR_STRENGTH * lightColor * specular * NdotL;
    return diffuse + specularLight;
}

void main()
{
    vec4 albedoSample = texture(u_albedoMap, vUV);
    vec3 diffuseColor = albedoSample.rgb * u_baseColor;
    vec3 specularMask = texture(u_specularMap, vUV).rgb;

    vec3 N = length(vWorldNormal) > 1e-5
        ? normalize(vWorldNormal)
        : vec3(0.0, 1.0, 0.0);
    vec3 V = normalize(u_cameraPos - vWorldPos);

    // Hemisphere ambient keeps surfaces facing away from the lights readable.
    vec3 ambient = diffuseColor * mix(GROUND_AMBIENT, SKY_AMBIENT, N.y * 0.5 + 0.5);

    // Main point light above the scene.
    vec3 L = normalize(u_lightPos - vWorldPos);
    vec3 radiance = LIGHT_COLOR * LIGHT_INTENSITY;
    vec3 color = ambient
        + blinnPhong(N, V, L, radiance, diffuseColor, specularMask);

    FragColor = vec4(color, albedoSample.a * u_alpha);
}
