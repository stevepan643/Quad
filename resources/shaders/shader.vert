#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aUV;
layout (location = 3) in vec3 aNormal;

uniform mat4 u_model;
uniform mat4 u_view;
uniform mat4 u_projection;
uniform mat3 u_normalMatrix;

out vec2 vUV;
out vec3 vWorldPos;
out vec3 vWorldNormal;

void main()
{
    vec4 worldPos = u_model * vec4(aPos, 1.0);

    vUV = aUV;
    vWorldPos = worldPos.xyz;

    vec3 normal = u_normalMatrix * aNormal;
    // Meshes without normals get the zero attribute; keep lighting sane.
    vWorldNormal = length(normal) > 1e-5
        ? normalize(normal)
        : vec3(0.0, 0.0, 1.0);

    gl_Position = u_projection * u_view * worldPos;
}
