#include "math/Mat4.hpp"
#include "mesh/Mesh.hpp"
#include "mesh/ObjParser.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace {

constexpr float kEpsilon = 0.0001f;

bool close(float a, float b) {
    return std::fabs(a - b) < kEpsilon;
}

void expectVec(const scop::Vec3& actual, const scop::Vec3& expected) {
    assert(close(actual.x, expected.x));
    assert(close(actual.y, expected.y));
    assert(close(actual.z, expected.z));
}

scop::Vec3 transformPoint(const scop::Mat4& matrix, const scop::Vec3& point) {
    const float* m = matrix.data();
    return {
        m[0] * point.x + m[4] * point.y + m[8] * point.z + m[12],
        m[1] * point.x + m[5] * point.y + m[9] * point.z + m[13],
        m[2] * point.x + m[6] * point.y + m[10] * point.z + m[14],
    };
}

void testMeshCenterAndPivot() {
    const std::vector<scop::Vec3> positions = {
        {-4.0f, -2.0f, -1.0f},
        { 2.0f, -2.0f, -1.0f},
        { 2.0f,  2.0f,  3.0f},
        { 2.0f,  2.0f, -1.0f},
        {99.0f, 99.0f, 99.0f}, // deliberately unreferenced
    };
    const std::vector<uint32_t> triangles = {0, 1, 2, 0, 2, 3};

    scop::Mesh mesh = scop::Mesh::build(positions, triangles);
    assert(!mesh.empty());
    assert(mesh.triangleCount() == 2);
    expectVec(mesh.center, {-1.0f, 0.0f, 1.0f});
    expectVec(mesh.boundsMin, {-4.0f, -2.0f, -1.0f});
    expectVec(mesh.boundsMax, {2.0f, 2.0f, 3.0f});
    for (const scop::Vertex& vertex : mesh.vertices) {
        assert(vertex.uv.x >= 0.0f && vertex.uv.x <= 1.0f);
        assert(vertex.uv.y >= 0.0f && vertex.uv.y <= 1.0f);
    }

    const scop::Vec3 offset{3.0f, -2.0f, 5.0f};
    scop::Mat4 model = scop::Mat4::translate(offset)
                     * scop::Mat4::rotateZ(0.7f)
                     * scop::Mat4::rotateY(-0.4f)
                     * scop::Mat4::rotateX(1.1f)
                     * scop::Mat4::translate(mesh.center * -1.0f);
    expectVec(transformPoint(model, mesh.center), offset);
}

void testObjVariants() {
    scop::Mesh relative =
        scop::ObjParser::loadFromFile("tests/fixtures/negative_indices.obj");
    assert(relative.triangleCount() == 2);
    expectVec(relative.center, {0.0f, 0.0f, 0.0f});

    scop::Mesh invalid =
        scop::ObjParser::loadFromFile("tests/fixtures/invalid_face.obj");
    assert(invalid.triangleCount() == 1);

    scop::Mesh logo = scop::ObjParser::loadFromFile("resources/42.obj");
    scop::Mesh teapot = scop::ObjParser::loadFromFile("resources/teapot2.obj");
    assert(logo.triangleCount() == 76);
    assert(teapot.triangleCount() == 6320);
}

void testMissingObjFails() {
    bool threw = false;
    try {
        (void)scop::ObjParser::loadFromFile("tests/fixtures/missing.obj");
    } catch (const std::runtime_error&) {
        threw = true;
    }
    assert(threw);
}

} // namespace

int main() {
    testMeshCenterAndPivot();
    testObjVariants();
    testMissingObjFails();
    std::cout << "scop core tests: OK\n";
    return 0;
}
