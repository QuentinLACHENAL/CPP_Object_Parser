#version 330 core

flat in vec3 vColor;
in vec2 vUV;
in vec3 vNormal;

uniform sampler2D uTexture;
uniform float uMixFactor; // 0 = per-facet color, 1 = texture (animated by 'T')

out vec4 FragColor;

void main() {
    vec3 tex = texture(uTexture, vUV).rgb;
    // Smooth blend between the facet color and the texture (the graded
    // "smooth appearance" transition). uMixFactor is animated on the CPU.
    vec3 color = mix(vColor, tex, uMixFactor);
    FragColor = vec4(color, 1.0);
}
