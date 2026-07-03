#pragma once

#include "mesh/Mesh.hpp"

#include <string>

namespace scop {

// Hand-written Wavefront .obj loader (no external obj library, as required).
//
// Supports:
//   v  x y z [w]                     vertex positions (w ignored)
//   f  a b c ...                     faces of any size (fan-triangulated)
//   f  a/b  a/b/c  a//c              pos / pos-uv / pos-uv-normal / pos-normal
//   negative (relative) indices
// Ignores (cleanly): vt, vn, o, g, s, usemtl, mtllib, comments, blank lines.
//
// Throws std::runtime_error on unrecoverable errors (missing file, no geometry).
class ObjParser {
public:
    static Mesh loadFromFile(const std::string& path);
};

} // namespace scop
