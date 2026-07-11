#version 330 core

in vec2 vUv;

uniform float uTime;
uniform float uSynthMix; // fade amount (alpha), 0..1
uniform float uAspect;

out vec4 FragColor;

// ~1px anti-aliased grid line at any density (constant width via screen-space
// derivative), so the receding grid never aliases into noise near the horizon.
float gridLine(float x) {
    float f = fract(x);
    float d = min(f, 1.0 - f);
    float w = fwidth(x) * 1.5;
    return 1.0 - smoothstep(0.0, w, d);
}

void main() {
    vec2 uv = vUv;
    float horizon = 0.45;

    // Slow blue <-> pink oscillation shared by the sun and the grid.
    float osc = 0.5 + 0.5 * sin(uTime * 0.7);
    vec3 pink = vec3(1.0, 0.15, 0.7);
    vec3 blue = vec3(0.2, 0.55, 1.0);
    vec3 neon = mix(blue, pink, osc);

    // --- Sky gradient ---
    vec3 top = vec3(0.04, 0.02, 0.12);
    vec3 low = vec3(0.35, 0.06, 0.32);
    float t = clamp((uv.y - horizon) / (1.0 - horizon), 0.0, 1.0);
    vec3 col = mix(low, top, t);

    // --- Retro sun with horizontal cut bands ---
    vec2 d = uv - vec2(0.5, horizon + 0.17);
    d.x *= uAspect;
    float sun = length(d);
    vec3 sunCol = mix(vec3(1.0, 0.85, 0.3), pink, clamp(horizon + 0.33 - uv.y, 0.0, 1.0));
    float disc = smoothstep(0.17, 0.165, sun);
    float band = step(0.0, sin(uv.y * 160.0));
    float cut = (uv.y < horizon + 0.17) ? band : 1.0;
    col = mix(col, sunCol, disc * cut);
    col += sunCol * smoothstep(0.45, 0.0, sun) * 0.25; // glow halo

    // --- Neon grid floor (below the horizon) ---
    if (uv.y < horizon) {
        float persp = 0.22 / max(horizon - uv.y, 0.0015);
        float gx = gridLine((uv.x - 0.5) * persp * 6.0);
        float gz = gridLine(persp * 2.5 - uTime * 1.5);
        float grid = max(gx, gz);
        float fade = smoothstep(0.0, 0.16, horizon - uv.y);
        vec3 ground = vec3(0.02, 0.0, 0.05);
        col = ground + neon * grid * fade * 1.6;
        col += neon * smoothstep(0.025, 0.0, horizon - uv.y) * 0.9; // horizon glow
    }

    FragColor = vec4(col, uSynthMix);
}
