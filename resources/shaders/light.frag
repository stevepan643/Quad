#version 330 core

in vec2 vUV;
out vec4 FragColor;

uniform vec3      u_baseColor;
uniform float     u_alpha;
uniform sampler2D u_albedoMap;

void main()
{
    // The light cube has no texture; the resource manager supplies a white
    // fallback texture, so this renders as a plain white emissive-looking cube.
    vec4 tex = texture(u_albedoMap, vUV);
    FragColor = vec4(tex.rgb * u_baseColor, tex.a * u_alpha);
}
