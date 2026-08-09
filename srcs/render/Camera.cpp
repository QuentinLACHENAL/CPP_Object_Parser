#include "render/Camera.hpp"

#include <algorithm>
#include <cmath>

namespace scop {

Vec3 Camera::computeEye() const {
    float cp = std::cos(_pitch);
    return _center + Vec3{ _distance * cp * std::sin(_yaw),
                           _distance * std::sin(_pitch),
                           _distance * cp * std::cos(_yaw) };
}

void Camera::frame(const Mesh& mesh, float aspect) {
    _aspect = aspect;
    // App's model matrix recenters every mesh at the world origin before it is
    // drawn, so the camera must frame that transformed position, not the OBJ's
    // original coordinates.
    _center = Vec3{0.0f, 0.0f, 0.0f};
    _radius = mesh.radius;

    // Distance so the object's radius fits vertically, with a small margin.
    _distance = (_radius / std::tan(_fovY * 0.5f)) * 1.4f;
    _baseDistance = _distance;
    _yaw = 0.0f;
    _pitch = 0.0f;
    _up = Vec3{0.0f, 1.0f, 0.0f};
}

Mat4 Camera::view() const {
    return Mat4::lookAt(computeEye(), _center, _up);
}

Mat4 Camera::projection() const {
    // Recomputed from the live distance so zoom never clips the object.
    float nearP = std::max(0.01f, _distance - _radius * 2.0f);
    float farP = _distance + _radius * 4.0f;
    return Mat4::perspective(_fovY, _aspect, nearP, farP);
}

#ifdef BONUS
void Camera::orbit(float dYaw, float dPitch) {
    _yaw += dYaw;
    // Clamp the pitch just short of the poles so `up` never flips.
    _pitch = std::clamp(_pitch + dPitch, -1.4f, 1.4f);
}

void Camera::zoom(float factor) {
    // Keep the eye outside the bounding sphere so zoom cannot enter the mesh.
    _distance = std::clamp(_distance * factor, _radius * 1.1f, _radius * 20.0f);
}

void Camera::resetView() {
    _yaw = 0.0f;
    _pitch = 0.0f;
    _distance = _baseDistance;
}
#endif

} // namespace scop
