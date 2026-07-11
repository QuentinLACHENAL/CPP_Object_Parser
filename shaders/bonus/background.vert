#version 330 core

// Fullscreen triangle generated from gl_VertexID (no VBO needed): covers the
// whole screen with a single oversized triangle.
out vec2 vUv;

void main() {
    vec2 p = vec2[3](vec2(-1.0, -1.0), vec2(3.0, -1.0), vec2(-1.0, 3.0))[gl_VertexID];
    vUv = p * 0.5 + 0.5;
    gl_Position = vec4(p, 0.0, 1.0);
}
