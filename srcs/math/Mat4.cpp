#include "math/Mat4.hpp"

#include <cmath>

namespace scop {

// Helper: index into column-major storage, (row, col) -> m[col*4 + row].
static inline int idx(int row, int col) { return col * 4 + row; }

Mat4 Mat4::identity() {
    return Mat4{}; // default member init is already the identity
}

Mat4 Mat4::operator*(const Mat4& rhs) const {
    Mat4 r;
    for (int col = 0; col < 4; ++col) {
        for (int row = 0; row < 4; ++row) {
            float sum = 0.0f;
            for (int k = 0; k < 4; ++k)
                sum += m[idx(row, k)] * rhs.m[idx(k, col)];
            r.m[idx(row, col)] = sum;
        }
    }
    return r;
}

Mat4 Mat4::translate(const Vec3& t) {
    Mat4 r; // identity
    r.m[idx(0, 3)] = t.x;
    r.m[idx(1, 3)] = t.y;
    r.m[idx(2, 3)] = t.z;
    return r;
}

Mat4 Mat4::scale(const Vec3& s) {
    Mat4 r;
    r.m[idx(0, 0)] = s.x;
    r.m[idx(1, 1)] = s.y;
    r.m[idx(2, 2)] = s.z;
    return r;
}

Mat4 Mat4::rotateX(float a) {
    Mat4 r;
    float c = std::cos(a), s = std::sin(a);
    r.m[idx(1, 1)] = c;  r.m[idx(1, 2)] = -s;
    r.m[idx(2, 1)] = s;  r.m[idx(2, 2)] = c;
    return r;
}

Mat4 Mat4::rotateY(float a) {
    Mat4 r;
    float c = std::cos(a), s = std::sin(a);
    r.m[idx(0, 0)] = c;   r.m[idx(0, 2)] = s;
    r.m[idx(2, 0)] = -s;  r.m[idx(2, 2)] = c;
    return r;
}

Mat4 Mat4::rotateZ(float a) {
    Mat4 r;
    float c = std::cos(a), s = std::sin(a);
    r.m[idx(0, 0)] = c;  r.m[idx(0, 1)] = -s;
    r.m[idx(1, 0)] = s;  r.m[idx(1, 1)] = c;
    return r;
}

Mat4 Mat4::rotate(float a, const Vec3& axisIn) {
    Vec3 ax = normalize(axisIn);
    float c = std::cos(a), s = std::sin(a);
    float t = 1.0f - c;
    float x = ax.x, y = ax.y, z = ax.z;

    Mat4 r;
    r.m[idx(0, 0)] = t * x * x + c;
    r.m[idx(1, 0)] = t * x * y + s * z;
    r.m[idx(2, 0)] = t * x * z - s * y;

    r.m[idx(0, 1)] = t * x * y - s * z;
    r.m[idx(1, 1)] = t * y * y + c;
    r.m[idx(2, 1)] = t * y * z + s * x;

    r.m[idx(0, 2)] = t * x * z + s * y;
    r.m[idx(1, 2)] = t * y * z - s * x;
    r.m[idx(2, 2)] = t * z * z + c;
    return r;
}

Mat4 Mat4::perspective(float fovY, float aspect, float near, float far) {
    float f = 1.0f / std::tan(fovY * 0.5f);
    Mat4 r;
    // Start from zero; only set the non-zero entries.
    for (int i = 0; i < 16; ++i)
        r.m[i] = 0.0f;
    r.m[idx(0, 0)] = f / aspect;
    r.m[idx(1, 1)] = f;
    r.m[idx(2, 2)] = (far + near) / (near - far);
    r.m[idx(2, 3)] = (2.0f * far * near) / (near - far);
    r.m[idx(3, 2)] = -1.0f;
    return r;
}

Mat4 Mat4::lookAt(const Vec3& eye, const Vec3& center, const Vec3& up) {
    Vec3 f = normalize(center - eye); // forward
    Vec3 s = normalize(cross(f, up)); // right
    Vec3 u = cross(s, f);             // true up

    Mat4 r;
    r.m[idx(0, 0)] = s.x;  r.m[idx(0, 1)] = s.y;  r.m[idx(0, 2)] = s.z;
    r.m[idx(1, 0)] = u.x;  r.m[idx(1, 1)] = u.y;  r.m[idx(1, 2)] = u.z;
    r.m[idx(2, 0)] = -f.x; r.m[idx(2, 1)] = -f.y; r.m[idx(2, 2)] = -f.z;
    r.m[idx(0, 3)] = -dot(s, eye);
    r.m[idx(1, 3)] = -dot(u, eye);
    r.m[idx(2, 3)] = dot(f, eye);
    return r;
}

} // namespace scop
