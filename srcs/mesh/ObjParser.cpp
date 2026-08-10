#include "mesh/ObjParser.hpp"

#include <algorithm>
#include <cstddef>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <limits>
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

struct Point2d {
    double x;
    double y;
};

struct Point3d {
    double x;
    double y;
    double z;
};

struct PolygonVertex {
    uint32_t positionIndex;
    Point2d point;
};

static Point3d newellNormal(const std::vector<uint32_t>& face,
                            const std::vector<Vec3>& positions) {
    Point3d normal{0.0, 0.0, 0.0};
    for (std::size_t i = 0; i < face.size(); ++i) {
        const Vec3& current = positions[face[i]];
        const Vec3& next = positions[face[(i + 1) % face.size()]];
        normal.x += (static_cast<double>(current.y) - next.y)
                  * (static_cast<double>(current.z) + next.z);
        normal.y += (static_cast<double>(current.z) - next.z)
                  * (static_cast<double>(current.x) + next.x);
        normal.z += (static_cast<double>(current.x) - next.x)
                  * (static_cast<double>(current.y) + next.y);
    }
    return normal;
}

// Project along the dominant component of the polygon normal. This maximizes
// the projected area and remains stable for faces that are only approximately
// coplanar. The final triangles still use the original 3D positions.
static Point2d projectPoint(const Vec3& point, const Point3d& normal) {
    double ax = std::fabs(normal.x);
    double ay = std::fabs(normal.y);
    double az = std::fabs(normal.z);
    if (ax >= ay && ax >= az)
        return {point.y, point.z};
    if (ay >= ax && ay >= az)
        return {point.x, point.z};
    return {point.x, point.y};
}

static double cross2d(const Point2d& a, const Point2d& b, const Point2d& c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

static double distanceSquared(const Point2d& a, const Point2d& b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return dx * dx + dy * dy;
}

static double signedArea(const std::vector<PolygonVertex>& polygon) {
    double twiceArea = 0.0;
    for (std::size_t i = 0; i < polygon.size(); ++i) {
        const Point2d& current = polygon[i].point;
        const Point2d& next = polygon[(i + 1) % polygon.size()].point;
        twiceArea += current.x * next.y - next.x * current.y;
    }
    return twiceArea * 0.5;
}

static bool pointInTriangle(const Point2d& point, const Point2d& a,
                            const Point2d& b, const Point2d& c,
                            double orientation, double epsilon) {
    double ab = orientation * cross2d(a, b, point);
    double bc = orientation * cross2d(b, c, point);
    double ca = orientation * cross2d(c, a, point);
    return ab >= -epsilon && bc >= -epsilon && ca >= -epsilon;
}

static bool pointOnSegment(const Point2d& point, const Point2d& a,
                           const Point2d& b, double linearEpsilon,
                           double areaEpsilon) {
    if (std::fabs(cross2d(a, b, point)) > areaEpsilon)
        return false;
    return point.x >= std::min(a.x, b.x) - linearEpsilon
        && point.x <= std::max(a.x, b.x) + linearEpsilon
        && point.y >= std::min(a.y, b.y) - linearEpsilon
        && point.y <= std::max(a.y, b.y) + linearEpsilon;
}

static bool segmentsIntersect(const Point2d& a, const Point2d& b,
                              const Point2d& c, const Point2d& d,
                              double linearEpsilon, double areaEpsilon) {
    double abc = cross2d(a, b, c);
    double abd = cross2d(a, b, d);
    double cda = cross2d(c, d, a);
    double cdb = cross2d(c, d, b);
    bool properIntersection = ((abc > areaEpsilon && abd < -areaEpsilon)
                            || (abc < -areaEpsilon && abd > areaEpsilon))
                           && ((cda > areaEpsilon && cdb < -areaEpsilon)
                            || (cda < -areaEpsilon && cdb > areaEpsilon));
    if (properIntersection)
        return true;
    return pointOnSegment(c, a, b, linearEpsilon, areaEpsilon)
        || pointOnSegment(d, a, b, linearEpsilon, areaEpsilon)
        || pointOnSegment(a, c, d, linearEpsilon, areaEpsilon)
        || pointOnSegment(b, c, d, linearEpsilon, areaEpsilon);
}

static bool isSimplePolygon(const std::vector<PolygonVertex>& polygon,
                            double linearEpsilon, double areaEpsilon) {
    for (std::size_t i = 0; i < polygon.size(); ++i) {
        std::size_t iNext = (i + 1) % polygon.size();
        for (std::size_t j = i + 1; j < polygon.size(); ++j) {
            std::size_t jNext = (j + 1) % polygon.size();
            if (i == j || iNext == j || jNext == i)
                continue;
            if (segmentsIntersect(polygon[i].point, polygon[iNext].point,
                                  polygon[j].point, polygon[jNext].point,
                                  linearEpsilon, areaEpsilon))
                return false;
        }
    }
    return true;
}

static void removeRedundantVertices(std::vector<PolygonVertex>& polygon,
                                    double linearEpsilon,
                                    double areaEpsilon) {
    bool changed = true;
    while (changed && polygon.size() > 3) {
        changed = false;
        for (std::size_t i = 0; i < polygon.size(); ++i) {
            std::size_t previous = (i + polygon.size() - 1) % polygon.size();
            std::size_t next = (i + 1) % polygon.size();
            const Point2d& a = polygon[previous].point;
            const Point2d& b = polygon[i].point;
            const Point2d& c = polygon[next].point;
            if (distanceSquared(a, b) <= linearEpsilon * linearEpsilon
                || distanceSquared(b, c) <= linearEpsilon * linearEpsilon) {
                polygon.erase(polygon.begin() + static_cast<std::ptrdiff_t>(i));
                changed = true;
                break;
            }
            double collinearity = std::fabs(cross2d(a, b, c));
            double beforeX = a.x - b.x;
            double beforeY = a.y - b.y;
            double afterX = c.x - b.x;
            double afterY = c.y - b.y;
            bool liesBetween = beforeX * afterX + beforeY * afterY <= 0.0;
            if (collinearity <= areaEpsilon && liesBetween) {
                polygon.erase(polygon.begin() + static_cast<std::ptrdiff_t>(i));
                changed = true;
                break;
            }
        }
    }
}

// Ear clipping handles any simple concave polygon. For a non-coplanar OBJ face,
// topology is chosen in its most stable 2D projection and each emitted triangle
// retains the face's original 3D vertices. No partial output is committed when
// a degenerate or self-intersecting face cannot be triangulated safely.
static bool triangulateFace(const std::vector<uint32_t>& face,
                            const std::vector<Vec3>& positions,
                            std::vector<uint32_t>& output) {
    if (face.size() < 3)
        return false;

    Point3d normal = newellNormal(face, positions);
    double normalMagnitude = std::fabs(normal.x) + std::fabs(normal.y)
                           + std::fabs(normal.z);
    if (!std::isfinite(normalMagnitude) || normalMagnitude <= 0.0)
        return false;

    std::vector<PolygonVertex> polygon;
    polygon.reserve(face.size());
    double minX = std::numeric_limits<double>::max();
    double minY = std::numeric_limits<double>::max();
    double maxX = -std::numeric_limits<double>::max();
    double maxY = -std::numeric_limits<double>::max();
    for (uint32_t index : face) {
        Point2d point = projectPoint(positions[index], normal);
        polygon.push_back({index, point});
        minX = std::min(minX, point.x);
        minY = std::min(minY, point.y);
        maxX = std::max(maxX, point.x);
        maxY = std::max(maxY, point.y);
    }

    double extent = std::max(maxX - minX, maxY - minY);
    if (!std::isfinite(extent) || extent <= 0.0)
        return false;
    double linearEpsilon = extent * 1e-7;
    double areaEpsilon = extent * extent * 1e-10;
    removeRedundantVertices(polygon, linearEpsilon, areaEpsilon);
    if (polygon.size() < 3)
        return false;
    if (!isSimplePolygon(polygon, linearEpsilon, areaEpsilon))
        return false;

    double area = signedArea(polygon);
    if (!std::isfinite(area) || std::fabs(area) <= areaEpsilon)
        return false;
    double orientation = area > 0.0 ? 1.0 : -1.0;

    std::vector<uint32_t> result;
    result.reserve((polygon.size() - 2) * 3);
    while (polygon.size() > 3) {
        bool foundEar = false;
        for (std::size_t i = 0; i < polygon.size(); ++i) {
            std::size_t previous = (i + polygon.size() - 1) % polygon.size();
            std::size_t next = (i + 1) % polygon.size();
            const Point2d& a = polygon[previous].point;
            const Point2d& b = polygon[i].point;
            const Point2d& c = polygon[next].point;
            if (orientation * cross2d(a, b, c) <= areaEpsilon)
                continue;

            bool containsVertex = false;
            for (std::size_t j = 0; j < polygon.size(); ++j) {
                if (j == previous || j == i || j == next)
                    continue;
                if (pointInTriangle(polygon[j].point, a, b, c,
                                    orientation, areaEpsilon)) {
                    containsVertex = true;
                    break;
                }
            }
            if (containsVertex)
                continue;

            result.push_back(polygon[previous].positionIndex);
            result.push_back(polygon[i].positionIndex);
            result.push_back(polygon[next].positionIndex);
            polygon.erase(polygon.begin() + static_cast<std::ptrdiff_t>(i));
            foundEar = true;
            break;
        }
        if (!foundEar)
            return false;
    }

    if (orientation * cross2d(polygon[0].point, polygon[1].point,
                              polygon[2].point) <= areaEpsilon)
        return false;
    result.push_back(polygon[0].positionIndex);
    result.push_back(polygon[1].positionIndex);
    result.push_back(polygon[2].positionIndex);
    output.insert(output.end(), result.begin(), result.end());
    return true;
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
            (void)triangulateFace(face, positions, triangles);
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
