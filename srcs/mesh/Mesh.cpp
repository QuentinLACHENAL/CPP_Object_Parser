#include "mesh/Mesh.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace scop {

// Deterministic grayscale per facet. A hash of the triangle index gives each
// face a distinct, stable shade so adjacent facets are visibly separated
// (matches the 42-logo "shades of gray" requirement).
static float facetGray(std::size_t faceIndex) {
    float s = std::sin(static_cast<float>(faceIndex) * 12.9898f) * 43758.5453f;
    float frac = s - std::floor(s);          // in [0, 1)
    return 0.30f + 0.60f * frac;             // keep it readable: mid-to-light gray
}

// Geometric normal of a triangle (right-hand rule). Falls back to +Z on a
// degenerate (zero-area) triangle so we never emit NaNs.
static Vec3 triangleNormal(const Vec3& a, const Vec3& b, const Vec3& c) {
    Vec3 n = cross(b - a, c - a);
    float len = length(n);
    if (len == 0.0f)
        return {0.0f, 0.0f, 1.0f};
    return n / len;
}

Mesh Mesh::build(const std::vector<Vec3>& positions,
                 const std::vector<uint32_t>& tri) {
    Mesh mesh;
    if (positions.empty() || tri.size() < 3)
        return mesh; // empty mesh; caller reports the error

    // --- Bounds + visual center over positions used by valid triangles --------
    Vec3 lo{ std::numeric_limits<float>::max(),
             std::numeric_limits<float>::max(),
             std::numeric_limits<float>::max() };
    Vec3 hi{ -std::numeric_limits<float>::max(),
             -std::numeric_limits<float>::max(),
             -std::numeric_limits<float>::max() };
    bool hasValidTriangle = false;
    for (std::size_t t = 0; t + 2 < tri.size(); t += 3) {
        uint32_t ids[3] = {tri[t], tri[t + 1], tri[t + 2]};
        if (ids[0] >= positions.size() || ids[1] >= positions.size()
            || ids[2] >= positions.size())
            continue;
        hasValidTriangle = true;
        for (uint32_t id : ids) {
            const Vec3& p = positions[id];
            lo.x = std::min(lo.x, p.x); lo.y = std::min(lo.y, p.y); lo.z = std::min(lo.z, p.z);
            hi.x = std::max(hi.x, p.x); hi.y = std::max(hi.y, p.y); hi.z = std::max(hi.z, p.z);
        }
    }
    if (!hasValidTriangle)
        return mesh;
    mesh.boundsMin = lo;
    mesh.boundsMax = hi;
    // The v5 subject defines the object's local origin at its center. The
    // bounding-box midpoint is stable for asymmetric meshes and corresponds to
    // their visual center; a vertex average is biased by uneven tessellation.
    // Unreferenced OBJ positions are ignored so they cannot distort framing.
    mesh.center = (lo + hi) * 0.5f;
    mesh.radius = length(hi - lo) * 0.5f;
    if (mesh.radius == 0.0f)
        mesh.radius = 1.0f;

    Vec3 size = hi - lo;
    // Guard against flat axes so planar-UV divisions stay finite. Project on
    // the two largest dimensions: for a flat model such as the 42 logo this
    // maps the complete animal image onto its broad front/back faces instead
    // of squeezing it across the thin edge.
    float sx = size.x != 0.0f ? size.x : 1.0f;
    float sy = size.y != 0.0f ? size.y : 1.0f;
    float sz = size.z != 0.0f ? size.z : 1.0f;

    // --- Expand each triangle into 3 vertices --------------------------------
    std::size_t triCount = tri.size() / 3;
    mesh.vertices.reserve(triCount * 3);
    mesh.indices.reserve(triCount * 3);

    for (std::size_t t = 0; t < triCount; ++t) {
        uint32_t i0 = tri[t * 3 + 0];
        uint32_t i1 = tri[t * 3 + 1];
        uint32_t i2 = tri[t * 3 + 2];
        // Skip out-of-range triangles defensively (parser already validates).
        if (i0 >= positions.size() || i1 >= positions.size() || i2 >= positions.size())
            continue;

        const Vec3& p0 = positions[i0];
        const Vec3& p1 = positions[i1];
        const Vec3& p2 = positions[i2];

        Vec3 n = triangleNormal(p0, p1, p2);
        float g = facetGray(t);
        Vec3 color{g, g, g};

        const Vec3 pts[3] = {p0, p1, p2};
        for (const Vec3& p : pts) {
            Vertex v;
            v.position = p;
            v.color = color;
            v.normal = n;
            if (size.x <= size.y && size.x <= size.z)
                v.uv = {(p.y - lo.y) / sy, (p.z - lo.z) / sz}; // project along X
            else if (size.y <= size.x && size.y <= size.z)
                v.uv = {(p.x - lo.x) / sx, (p.z - lo.z) / sz}; // project along Y
            else
                v.uv = {(p.x - lo.x) / sx, (p.y - lo.y) / sy}; // project along Z

            mesh.indices.push_back(static_cast<uint32_t>(mesh.vertices.size()));
            mesh.vertices.push_back(v);
        }
    }
    return mesh;
}

} // namespace scop
