#version 330 core

in vec2 vUv;

uniform sampler2D uFont;
uniform int uTextMode;  // 1 = sample font glyph, 0 = solid panel
uniform vec3 uColor;
uniform float uAlpha;

out vec4 FragColor;

void main() {
    if (uTextMode == 1) {
        // Font atlas is a binary mask in the red channel.
        if (texture(uFont, vUv).r < 0.5)
            discard;
    }
    FragColor = vec4(uColor, uAlpha);
}
