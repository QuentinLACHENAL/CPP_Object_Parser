#pragma once

#include "math/Mat4.hpp"
#include "mesh/Mesh.hpp"

namespace scop {

// Perspective camera that auto-frames a mesh. Internally spherical (yaw/pitch/
// distance around the object centre): with yaw=pitch=0 it looks straight down
// -Z, exactly like a fixed front camera.
class Camera {
public:
    // Position the camera to frame `mesh`, given the window aspect ratio.
    void frame(const Mesh& mesh, float aspect);
    void setAspect(float aspect) { _aspect = aspect; }

    Mat4 view() const;
    Mat4 projection() const;
    Vec3 eye() const { return computeEye(); }

private:
    Vec3 _center{0, 0, 0};
    float _yaw = 0.0f;            // radians, around the vertical (Y) axis
    float _pitch = 0.0f;         // radians, around the horizontal (X) axis
    float _distance = 5.0f;      // eye distance from the centre
    float _radius = 1.0f;        // object radius (for near/far planes)
    Vec3 _up{0, 1, 0};
    float _fovY = 0.785398f;     // 45 degrees in radians
    float _aspect = 16.0f / 9.0f;

    Vec3 computeEye() const;
};

} // namespace scop
