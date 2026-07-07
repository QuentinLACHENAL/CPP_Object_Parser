#pragma once

#include "math/Vec.hpp"
#include "mesh/Mesh.hpp"
#include "render/Camera.hpp"
#include "render/Renderer.hpp"
#include "render/Shader.hpp"
#include "render/Window.hpp"

#include <string>

namespace scop {

// Top-level application: owns the window and all GL objects, and runs the main
// loop. Given a .obj path, it loads, uploads and displays the model spinning on
// its gravity-center vertical axis, movable on 3 axes.
class App {
public:
    // Takes an already-parsed mesh so a bad .obj fails before any window/GL
    // context is created (cleaner error path). `objPath` is used only for the
    // startup log line.
    App(const std::string& objPath, Mesh mesh);
    void run();

private:
    Window _window;
    Mesh _mesh;
    Renderer _renderer;
    Shader _shader;
    Camera _camera;

    // Animation / interaction state.
    float _angle = 0.0f;          // current rotation (radians)
    float _rotSpeed = 0.6f;       // radians per second
    Vec3 _offset{0, 0, 0};        // user translation (movement keys)
    float _moveSpeed = 1.0f;      // world units per second (scaled by radius)

    void processInput(float dt);
    void update(float dt);
    void render();
};

} // namespace scop
