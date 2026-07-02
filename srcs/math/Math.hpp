#pragma once

// Small shared helpers for the hand-written math library. No external math lib
// is used anywhere in this project (subject: matrices must be written by hand).

namespace scop {

constexpr float PI = 3.14159265358979323846f;

inline float radians(float degrees) {
    return degrees * (PI / 180.0f);
}

inline float clampf(float v, float lo, float hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

} // namespace scop
