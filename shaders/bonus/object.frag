#version 330 core

flat in vec3 vColor;
in vec2 vUV;
flat in vec3 vNormal;
flat in vec3 vObjNormal;
in vec3 vWorldPos;
in vec3 vObjPos;

uniform sampler2D uTexture;
uniform float uMixFactor;   // 0 = facet color, 1 = texture
uniform int   uLighting;    // flat Lambert on/off
uniform int   uTriplanar;   // 1 = non-stretched triplanar UVs, 0 = planar
uniform float uTexScale;    // world-space tiling for triplanar
uniform vec3  uViewPos;     // camera position (world) for the rim
uniform vec3  uLightDir;    // directional light
uniform float uSynthMix;    // 0..1 animated synthwave amount
uniform float uTime;

out vec4 FragColor;

// Triplanar projection: sample along the 3 axes and blend by |normal| so the
// pattern keeps its world-space scale on faces of any orientation (Bonus B).
vec3 triplanar(vec3 p, vec3 n) {
    vec3 an = abs(normalize(n));

    // Use only the dominant projection. This avoids blending two copies of
    // the image on small or oblique faces, which is undesirable for a
    // recognizable texture such as the kitten image.
    if (an.x >= an.y && an.x >= an.z)
        return texture(uTexture, p.yz * uTexScale).rgb;
    if (an.y >= an.x && an.y >= an.z)
        return texture(uTexture, p.xz * uTexScale).rgb;
    return texture(uTexture, p.xy * uTexScale).rgb;
}

float hash(float x) {
    return fract(sin(x) * 43758.5453);
}

void main() {
    vec3 N = normalize(vNormal);
    vec3 tex = (uTriplanar == 1)
        ? triplanar(vObjPos, normalize(vObjNormal))
        : texture(uTexture, vUV).rgb;
    vec3 base = mix(vColor, tex, uMixFactor);

    if (uLighting == 1) {
        vec3 L = normalize(-uLightDir);
        float diff = max(dot(N, L), 0.0);
        base *= (0.25 + 0.9 * diff); // ambient + diffuse
    }

    // ---- Synthwave overlay: neon rim + scanlines + glitch bands ----
    if (uSynthMix > 0.001) {
        vec3 V = normalize(uViewPos - vWorldPos);
        float rim = pow(1.0 - max(dot(N, V), 0.0), 3.0);
        vec3 pink = vec3(1.0, 0.15, 0.7);
        vec3 blue = vec3(0.2, 0.6, 1.0);
        vec3 neon = mix(blue, pink, clamp(vWorldPos.y * 0.5 + 0.5, 0.0, 1.0));

        float scan = 0.85 + 0.15 * sin(gl_FragCoord.y * 0.8 + uTime * 8.0);
        // Occasional bright horizontal glitch band that jumps over time.
        float band = step(0.97, hash(floor(gl_FragCoord.y / 6.0) + floor(uTime * 12.0)));

        vec3 synth = base * 0.35 * scan + neon * rim * 2.0 + neon * band * 0.6;
        base = mix(base, synth, uSynthMix);
    }

    FragColor = vec4(base, 1.0);
}
