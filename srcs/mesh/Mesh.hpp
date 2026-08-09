#pragma once

#include "math/Vec.hpp"

#include <cstdint>
#include <vector>

namespace scop {

// A GPU-ready vertex. Interleaved and uploaded as one VBO (see Renderer).
// Positions are duplicated per triangle so each face carries its own flat
// color and its own normal (flat shading + distinct facet colors).
struct Vertex {
    Vec3 position;
    Vec3 color;   // per-facet grayscale (generated; the objs have no colors)
    Vec2 uv;      // generated (the objs have no texture coords)
    Vec3 normal;  // per-triangle geometric normal
};

// CPU-side mesh: the parser produces positions + triangles, Mesh::build expands
// them into the flat vertex/index arrays the renderer uploads. It also carries
// the framing info the camera and the model matrix need.
class Mesh {
public:
    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;

    Vec3 center{0, 0, 0};         // bounding-box center = local origin/pivot
    Vec3 boundsMin{0, 0, 0};
    Vec3 boundsMax{0, 0, 0};
    float radius = 1.0f;          // half the bounding-box diagonal (camera framing)

    bool empty() const { return vertices.empty() || indices.empty(); }
    std::size_t triangleCount() const { return indices.size() / 3; }

    // Build a renderable mesh from unique positions and a flat list of triangle
    // indices (size is a multiple of 3, each triple = one triangle, 0-based into
    // `positions`). Computes bounds/center/radius, then expands into per-face
    // vertices with generated grayscale colors, geometric normals and adaptive
    // planar UVs on the two largest bounding-box dimensions.
    static Mesh build(const std::vector<Vec3>& positions,
                      const std::vector<uint32_t>& triangleIndices);
};

} // namespace scop
