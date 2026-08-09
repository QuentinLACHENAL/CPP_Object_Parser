#pragma once

#include "math/Vec.hpp"
#include "mesh/Mesh.hpp"
#include "render/Camera.hpp"
#include "render/Renderer.hpp"
#include "render/Shader.hpp"
#include "render/Texture.hpp"
#include "render/Window.hpp"

#ifdef BONUS
#include "bonus/Background.hpp"
#include "bonus/Hud.hpp"
#endif
#ifdef BONUS_MUSIC
#include "bonus/Audio.hpp"
#endif

#include <string>

namespace scop {

// Top-level application: owns the window and all GL objects, and runs the main
// loop. Given a .obj path, it loads, uploads and displays the model centered at
// the origin, with user-controlled rotation and translation on all three axes.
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
    Texture _texture;
    Camera _camera;

    // Animation / interaction state.
    float _autoAngle = 1.570796f; // begin with the 42 logo's broad face visible
    Vec3 _rotation{0, 0, 0};      // user rotations around X, Y and Z
    Vec3 _offset{0, 0, 0};        // user translation on X, Y and Z
    float _autoRotSpeed = 0.6f;   // automatic-spin radians per second
    float _rotationSpeed = 1.2f;  // user-controlled radians per second
    float _moveSpeed = 1.0f;      // world units per second (scaled by radius)
    bool _autoRotate = true;      // automatic Y spin can be paused (Space)

    // Color <-> texture blend, animated for the graded "smooth transition".
    float _mixFactor = 0.0f;      // 0 = per-facet color, 1 = texture
    float _mixTarget = 0.0f;      // where 'T' is currently driving it
    float _mixSpeed = 2.0f;       // units per second => ~0.5 s full fade

#ifdef BONUS
#ifdef BONUS_MUSIC
    Audio _audio;                 // optional soundtrack, opt-in build only
#endif
    Background _background;        // animated synthwave backdrop
    Hud _hud;                     // bottom-right toggle-state overlay
    float _time = 0.0f;           // running clock driving shader animation
    bool _lighting = true;        // flat Lambert shading (L)
    bool _triplanar = false;      // non-stretched texture projection (B)
    bool _wireframe = false;      // glPolygonMode toggle (P)
    bool _synth = false;          // synthwave mode target (Y)
    float _synthMix = 0.0f;       // animated 0..1 synthwave amount
    bool _dragging = false;       // left mouse button held (orbit)
    double _lastMouseX = 0.0;
    double _lastMouseY = 0.0;
#endif

    void processInput(float dt);
    void update(float dt);
    void render();
};

} // namespace scop
