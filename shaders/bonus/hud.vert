#version 330 core

layout(location = 0) in vec2 aPos; // screen pixels (origin bottom-left)
layout(location = 1) in vec2 aUv;

uniform float uViewW;
uniform float uViewH;

out vec2 vUv;

void main() {
    vUv = aUv;
    vec2 ndc = vec2(aPos.x / uViewW, aPos.y / uViewH) * 2.0 - 1.0;
    gl_Position = vec4(ndc, 0.0, 1.0);
}
