#include "App.hpp"

#include <glad/gl.h>

#include <iostream>
#include <utility>

namespace scop {

App::App(const std::string& objPath, Mesh mesh)
    : _window(1280, 720, "scop"),
      _mesh(std::move(mesh)),
      _shader("shaders/object.vert", "shaders/object.frag") {
    // Mesh is already parsed and validated by the caller (before any GL exists).
    _renderer.upload(_mesh);
    _camera.frame(_mesh, _window.aspect());

    std::cout << "scop - loaded " << objPath << " (" << _mesh.triangleCount()
              << " triangles)\n"
              << "  ESC:   quit\n";
}

void App::update(float dt) {
    _angle += _rotSpeed * dt;
}

void App::render() {
    glClearColor(0.10f, 0.10f, 0.12f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // model = spin-around-gravity-center. Read right-to-left: recenter on the
    // centroid, then rotate about the vertical (Y) axis there.
    Mat4 model = Mat4::rotateY(_angle)
               * Mat4::translate(_mesh.centroid * -1.0f);

    _camera.setAspect(_window.aspect());

    _shader.use();
    _shader.setMat4("uModel", model);
    _shader.setMat4("uView", _camera.view());
    _shader.setMat4("uProjection", _camera.projection());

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
        update(dt);

        render();
    }
}

} // namespace scop
