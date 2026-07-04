#version 330 core

flat in vec3 vColor;
in vec2 vUV;
in vec3 vNormal;

out vec4 FragColor;

void main() {
    // One flat shade per facet, straight from the vertex data.
    FragColor = vec4(vColor, 1.0);
}
