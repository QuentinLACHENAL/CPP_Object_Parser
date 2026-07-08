#include "App.hpp"

#include <glad/gl.h>

#include <algorithm>
#include <iostream>
#include <utility>

namespace scop {

App::App(const std::string& objPath, Mesh mesh)
    : _window(1280, 720, "scop"),
      _mesh(std::move(mesh)),
      _shader("shaders/object.vert", "shaders/object.frag"),
      _texture("assets/texture.bmp") {
    // Mesh is already parsed and validated by the caller (before any GL exists).
    _renderer.upload(_mesh);
    _camera.frame(_mesh, _window.aspect());

    // Movement speed scales with object size so it feels the same on any model.
    _moveSpeed = _mesh.radius;

    std::cout << "scop - loaded " << objPath << " (" << _mesh.triangleCount()
              << " triangles)\n"
              << "  move:  W/S = +/-Y   A/D = -/+X   Q/E = -/+Z\n"
              << "  T:     toggle color <-> texture (smooth fade)\n"
              << "  ESC:   quit\n";
}

void App::processInput(float dt) {
    Vec3 dir{0, 0, 0};
    if (_window.isKeyPressed(GLFW_KEY_W)) dir.y += 1.0f;
    if (_window.isKeyPressed(GLFW_KEY_S)) dir.y -= 1.0f;
    if (_window.isKeyPressed(GLFW_KEY_D)) dir.x += 1.0f;
    if (_window.isKeyPressed(GLFW_KEY_A)) dir.x -= 1.0f;
    if (_window.isKeyPressed(GLFW_KEY_E)) dir.z += 1.0f;
    if (_window.isKeyPressed(GLFW_KEY_Q)) dir.z -= 1.0f;
    _offset += dir * (_moveSpeed * dt);

    // 'T' flips the target; the actual factor eases toward it in update().
    if (_window.consumeKeyPress(GLFW_KEY_T))
        _mixTarget = (_mixTarget > 0.5f) ? 0.0f : 1.0f;
}

// Ease a value toward a target at a fixed rate (for smooth, reversible fades).
static float easeToward(float value, float target, float step) {
    if (value < target)
        return std::min(value + step, target);
    if (value > target)
        return std::max(value - step, target);
    return value;
}

void App::update(float dt) {
    _angle += _rotSpeed * dt;

    // Color <-> texture transition (~0.5 s end to end), reversible.
    _mixFactor = easeToward(_mixFactor, _mixTarget, _mixSpeed * dt);
}

void App::render() {
    glClearColor(0.10f, 0.10f, 0.12f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // model = move * spin-around-gravity-center.
    // Read right-to-left: recenter on the centroid, rotate about the vertical
    // (Y) axis there, then apply the user's translation.
    Mat4 model = Mat4::translate(_offset)
               * Mat4::rotateY(_angle)
               * Mat4::translate(_mesh.centroid * -1.0f);

    _camera.setAspect(_window.aspect());

    _texture.bind(0);

    _shader.use();
    _shader.setMat4("uModel", model);
    _shader.setMat4("uView", _camera.view());
    _shader.setMat4("uProjection", _camera.projection());
    _shader.setFloat("uMixFactor", _mixFactor);
    _shader.setInt("uTexture", 0);

    _renderer.draw();

    _window.swapBuffers();
}

void App::run() {
    float last = static_cast<float>(glfwGetTime());
    while (!_window.shouldClose()) {
        // While minimized/hidden, block on events instead of spinning or
        // stalling in the vsync swap: keeps the compositor's ping answered
        // (no "application not responding") and saves power.
        if (_window.isMinimized()) {
            _window.waitEvents();
            last = static_cast<float>(glfwGetTime());
            continue;
        }

        float now = static_cast<float>(glfwGetTime());
        float dt = now - last;
        last = now;
        // Clamp: after any stall (screen blank, resume from hidden) dt is huge;
        // cap it so the object never jumps.
        if (dt > 0.1f)
            dt = 0.1f;

        _window.pollEvents();
        processInput(dt);
        update(dt);

        render();
    }
}

} // namespace scop
