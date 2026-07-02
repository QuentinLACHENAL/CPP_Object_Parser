#pragma once

#include "math/Vec.hpp"

// Hand-written 4x4 matrix, written by hand as required by the subject.
//
// Storage is COLUMN-MAJOR: element at (row r, col c) lives at m[c * 4 + r].
// This is the layout OpenGL expects, so data() passes straight to
// glUniformMatrix4fv(loc, 1, GL_FALSE, mat.data()) with no transpose.
//
// Math convention: column vectors, v' = M * v.

namespace scop {

struct Mat4 {
    float m[16] = {
        1, 0, 0, 0,
        0, 1, 0, 0,
        0, 0, 1, 0,
        0, 0, 0, 1
    };

    const float* data() const { return m; }

    // Matrix product: this * rhs.
    Mat4 operator*(const Mat4& rhs) const;

    // --- Factories ----------------------------------------------------------
    static Mat4 identity();
    static Mat4 translate(const Vec3& t);
    static Mat4 scale(const Vec3& s);
    static Mat4 rotateX(float radians);
    static Mat4 rotateY(float radians);
    static Mat4 rotateZ(float radians);
    // Rotation about an arbitrary normalized axis (Rodrigues).
    static Mat4 rotate(float radians, const Vec3& axis);

    // Right-handed perspective projection. fovY in radians.
    static Mat4 perspective(float fovY, float aspect, float near, float far);
    // Right-handed view matrix.
    static Mat4 lookAt(const Vec3& eye, const Vec3& center, const Vec3& up);
};

} // namespace scop
