#version 330 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aColor;
layout(location = 2) in vec2 aUV;
layout(location = 3) in vec3 aNormal;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;

// `flat` => one shade / one normal per facet (crisp flat look, no smoothing).
flat out vec3 vColor;
out vec2 vUV;
flat out vec3 vNormal;
flat out vec3 vObjNormal; // for object-space triplanar weights
out vec3 vWorldPos;   // for view-dependent effects (neon rim)
out vec3 vObjPos;     // for object-space triplanar mapping

void main() {
    vColor = aColor;
    vUV = aUV;
    vNormal = mat3(uModel) * aNormal;
    vObjNormal = aNormal;
    vec4 world = uModel * vec4(aPos, 1.0);
    vWorldPos = world.xyz;
    vObjPos = aPos;
    gl_Position = uProjection * uView * world;
}
