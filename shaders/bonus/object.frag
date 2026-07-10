#version 330 core

flat in vec3 vColor;
in vec2 vUV;
flat in vec3 vNormal;
in vec3 vObjPos;

uniform sampler2D uTexture;
uniform float uMixFactor;   // 0 = facet color, 1 = texture
uniform int   uLighting;    // flat Lambert on/off
uniform int   uTriplanar;   // 1 = non-stretched triplanar UVs, 0 = planar
uniform float uTexScale;    // world-space tiling for triplanar
uniform vec3  uLightDir;    // directional light

out vec4 FragColor;

// Triplanar projection: sample along the 3 axes and blend by |normal| so the
// pattern keeps its world-space scale on faces of any orientation (Bonus B).
vec3 triplanar(vec3 p, vec3 n) {
    vec3 an = abs(normalize(n));
    an /= (an.x + an.y + an.z);
    vec3 xp = texture(uTexture, p.yz * uTexScale).rgb;
    vec3 yp = texture(uTexture, p.xz * uTexScale).rgb;
    vec3 zp = texture(uTexture, p.xy * uTexScale).rgb;
    return xp * an.x + yp * an.y + zp * an.z;
}

void main() {
    vec3 N = normalize(vNormal);
    vec3 tex = (uTriplanar == 1) ? triplanar(vObjPos, N) : texture(uTexture, vUV).rgb;
    vec3 base = mix(vColor, tex, uMixFactor);

    if (uLighting == 1) {
        vec3 L = normalize(-uLightDir);
        float diff = max(dot(N, L), 0.0);
        base *= (0.25 + 0.9 * diff); // ambient + diffuse
    }

    FragColor = vec4(base, 1.0);
}
