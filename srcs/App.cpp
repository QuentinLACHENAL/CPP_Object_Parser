#include "App.hpp"

#include <glad/gl.h>

#include <algorithm>
#include <iostream>
#include <utility>

namespace scop {

App::App(const std::string& objPath, Mesh mesh)
    : _window(1280, 720, "scop"),
      _mesh(std::move(mesh)),
#ifdef BONUS
      _shader("shaders/bonus/object.vert", "shaders/bonus/object.frag"),
#else
      _shader("shaders/object.vert", "shaders/object.frag"),
#endif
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
#ifdef BONUS
              << "  L:     toggle lighting         B: non-stretched texture\n"
              << "  Y:     SYNTHWAVE mode (neon + glitch + music)\n"
              << "  Space: auto-rotate on/off      P: wireframe    R: reset view\n"
              << "  +/-:   rotation speed          drag: orbit     wheel: zoom\n"
#endif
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

#ifdef BONUS
    if (_window.consumeKeyPress(GLFW_KEY_L)) _lighting = !_lighting;
    if (_window.consumeKeyPress(GLFW_KEY_B)) _triplanar = !_triplanar;
    if (_window.consumeKeyPress(GLFW_KEY_SPACE)) _autoRotate = !_autoRotate;
    if (_window.consumeKeyPress(GLFW_KEY_P)) _wireframe = !_wireframe;
    if (_window.consumeKeyPress(GLFW_KEY_R)) _camera.resetView();
    if (_window.consumeKeyPress(GLFW_KEY_Y)) {
        _synth = !_synth;
        if (_synth)
            _audio.playLoop("assets/audio/synthwave.mp3");
        else
            _audio.stop();
    }

    // Continuous rotation-speed tuning.
    if (_window.isKeyPressed(GLFW_KEY_EQUAL) || _window.isKeyPressed(GLFW_KEY_KP_ADD))
        _rotSpeed += 1.0f * dt;
    if (_window.isKeyPressed(GLFW_KEY_MINUS) || _window.isKeyPressed(GLFW_KEY_KP_SUBTRACT))
        _rotSpeed = std::max(0.0f, _rotSpeed - 1.0f * dt);

    // Left-drag orbits the camera; the wheel zooms.
    double mx, my;
    _window.mousePos(mx, my);
    if (_window.isMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT)) {
        if (_dragging)
            _camera.orbit(static_cast<float>(mx - _lastMouseX) * 0.005f,
                          static_cast<float>(my - _lastMouseY) * 0.005f);
        _dragging = true;
    } else {
        _dragging = false;
    }
    _lastMouseX = mx;
    _lastMouseY = my;

    double scroll = _window.consumeScrollY();
    if (scroll != 0.0)
        _camera.zoom(scroll > 0.0 ? 0.9f : 1.1f);
#endif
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
#ifdef BONUS
    _time += dt;
    if (_autoRotate)
        _angle += _rotSpeed * dt;
    _synthMix = easeToward(_synthMix, _synth ? 1.0f : 0.0f, 3.0f * dt);
#else
    _angle += _rotSpeed * dt;
#endif

    // Color <-> texture transition (~0.5 s end to end), reversible.
    _mixFactor = easeToward(_mixFactor, _mixTarget, _mixSpeed * dt);
}

void App::render() {
    glClearColor(0.10f, 0.10f, 0.12f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

#ifdef BONUS
    // Synthwave backdrop, drawn behind the object (fades in with the mode).
    _background.draw(_time, _synthMix, _window.aspect());
#endif

    // model = move * spin-around-gravity-center.
    // Read right-to-left: recenter on the centroid, rotate about the vertical
    // (Y) axis there, then apply the user's translation.
    Mat4 model = Mat4::translate(_offset)
               * Mat4::rotateY(_angle)
               * Mat4::translate(_mesh.centroid * -1.0f);

    _camera.setAspect(_window.aspect());

#ifdef BONUS
    glPolygonMode(GL_FRONT_AND_BACK, _wireframe ? GL_LINE : GL_FILL);
#endif

    _texture.bind(0);

    _shader.use();
    _shader.setMat4("uModel", model);
    _shader.setMat4("uView", _camera.view());
    _shader.setMat4("uProjection", _camera.projection());
    _shader.setFloat("uMixFactor", _mixFactor);
    _shader.setInt("uTexture", 0);

#ifdef BONUS
    _shader.setInt("uLighting", _lighting ? 1 : 0);
    _shader.setInt("uTriplanar", _triplanar ? 1 : 0);
    _shader.setFloat("uTexScale", 1.0f / _mesh.radius);
    Vec3 eye = _camera.eye();
    _shader.setVec3("uViewPos", eye.x, eye.y, eye.z);
    _shader.setVec3("uLightDir", -0.4f, -0.8f, -0.6f);
    _shader.setFloat("uSynthMix", _synthMix);
    _shader.setFloat("uTime", _time);
#endif

    _renderer.draw();

#ifdef BONUS
    // Bottom-right overlay: current toggle states (green = active).
    auto line = [](const std::string& label, bool on,
                   const char* onWord, const char* offWord) {
        HudLine l;
        l.text = label + (on ? onWord : offWord);
        l.r = on ? 0.45f : 0.62f;
        l.g = on ? 1.00f : 0.62f;
        l.b = on ? 0.55f : 0.68f;
        return l;
    };
    std::vector<HudLine> lines = {
        {"-- TOGGLES --", 0.95f, 0.82f, 0.30f},
        line("T texture  : ", _mixTarget > 0.5f, "ON", "OFF"),
        line("L lighting : ", _lighting, "ON", "OFF"),
        line("B texfit   : ", _triplanar, "TRIPLANAR", "PLANAR"),
        line("Y synthwave: ", _synth, "ON", "OFF"),
        line("SPACE spin : ", _autoRotate, "ON", "OFF"),
        line("P wireframe: ", _wireframe, "ON", "OFF"),
    };
    _hud.draw(lines, _window.width(), _window.height());
#endif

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
