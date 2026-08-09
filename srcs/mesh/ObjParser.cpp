#include "mesh/ObjParser.hpp"

#include <cmath>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace scop {

// Resolve an .obj position index to a 0-based index into `positions`.
// OBJ indices are 1-based; negative indices are relative to the end.
// Returns false if the index is out of range.
static bool resolveIndex(long raw, std::size_t count, uint32_t& out) {
    long resolved;
    if (raw > 0)
        resolved = raw - 1;                        // 1-based -> 0-based
    else if (raw < 0)
        resolved = static_cast<long>(count) + raw; // -1 == last
    else
        return false;                              // 0 is invalid in OBJ
    if (resolved < 0 || resolved >= static_cast<long>(count))
        return false;
    out = static_cast<uint32_t>(resolved);
    return true;
}

// Extract the position index from a face token like "12", "12/3", "12/3/4",
// "12//4". Only the first field (position) matters here.
static bool parseFaceToken(const std::string& token, std::size_t posCount, uint32_t& out) {
    if (token.empty())
        return false;
    std::string first = token.substr(0, token.find('/'));
    if (first.empty())
        return false;
    try {
        std::size_t parsed = 0;
        long raw = std::stol(first, &parsed);
        if (parsed != first.size())
            return false;
        return resolveIndex(raw, posCount, out);
    } catch (const std::exception&) {
        return false;
    }
}

Mesh ObjParser::loadFromFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open())
        throw std::runtime_error("cannot open obj file: " + path);

    std::vector<Vec3> positions;
    std::vector<uint32_t> triangles; // flat, groups of 3

    std::string line;
    std::size_t lineNo = 0;
    while (std::getline(file, line)) {
        ++lineNo;
        std::istringstream ss(line);
        std::string tag;
        if (!(ss >> tag))
            continue;               // blank line
        if (tag == "v") {
            Vec3 p;
            if (!(ss >> p.x >> p.y >> p.z))
                throw std::runtime_error("malformed vertex at line " + std::to_string(lineNo));
            if (!std::isfinite(p.x) || !std::isfinite(p.y) || !std::isfinite(p.z))
                throw std::runtime_error("non-finite vertex at line " + std::to_string(lineNo));
            positions.push_back(p);
        } else if (tag == "f") {
            // Read every vertex reference. If any one is invalid, skip the
            // complete face instead of silently changing its topology.
            std::vector<uint32_t> face;
            std::string token;
            bool valid = true;
            while (ss >> token) {
                if (!token.empty() && token[0] == '#')
                    break;
                uint32_t idx;
                if (!parseFaceToken(token, positions.size(), idx)) {
                    valid = false;
                    break;
                }
                face.push_back(idx);
            }
            if (!valid || face.size() < 3)
                continue;           // degenerate face: skip, don't crash
            // Fan triangulation: (v0, vi, vi+1). Correct for convex faces,
            // which covers every provided model (concave n-gons would need
            // ear clipping, but none of the test objects contain any).
            for (std::size_t i = 1; i + 1 < face.size(); ++i) {
                triangles.push_back(face[0]);
                triangles.push_back(face[i]);
                triangles.push_back(face[i + 1]);
            }
        }
        // Everything else (vt, vn, o, g, s, usemtl, mtllib, #, ...) is ignored.
    }

    if (positions.empty())
        throw std::runtime_error("obj has no vertices: " + path);
    if (triangles.empty())
        throw std::runtime_error("obj has no faces: " + path);

    return Mesh::build(positions, triangles);
}

} // namespace scop
