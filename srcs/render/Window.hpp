#pragma once

// glad MUST be included before GLFW. GLFW_INCLUDE_NONE tells GLFW not to pull
// in its own OpenGL headers, so glad is the single source of GL declarations.
#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <string>
#include <unordered_set>

namespace scop {

// Thin wrapper around the ONE external dependency we are allowed: a library for
// window creation + event handling (GLFW). Everything graphical beyond this
// (matrices, obj parsing, shaders) is written by hand.
class Window {
public:
    Window(int width, int height, const std::string& title);
    ~Window();

    // Non-copyable: it owns a unique GLFW/GL resource.
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    bool shouldClose() const;
    void pollEvents() const;
    void swapBuffers() const;

    // True when the window is iconified or has a zero-sized framebuffer.
    bool isMinimized() const;
    // Block until an event arrives (used while minimized to stay responsive
    // without spinning or stalling in the vsync buffer swap).
    void waitEvents() const;

    bool isKeyPressed(int key) const;

    // Edge-triggered: returns true exactly once per physical key press (used for
    // toggles like the color/texture switch, where held-key repeats are wrong).
    bool consumeKeyPress(int key);

    // Pointer input (used by the bonus orbit camera; harmless otherwise).
    void mousePos(double& x, double& y) const;
    bool isMouseButtonPressed(int button) const;
    double consumeScrollY(); // accumulated wheel delta since the last call

    int width() const { return _width; }
    int height() const { return _height; }
    float aspect() const { return static_cast<float>(_width) / static_cast<float>(_height); }
    GLFWwindow* handle() const { return _window; }

private:
    GLFWwindow* _window = nullptr;
    int _width;
    int _height;

    // Key-down events recorded by keyCallback, drained by consumeKeyPress.
    std::unordered_set<int> _justPressed;
    // Wheel delta accumulated by scrollCallback, drained by consumeScrollY.
    double _scrollY = 0.0;

    static void framebufferSizeCallback(GLFWwindow* win, int w, int h);
    static void keyCallback(GLFWwindow* win, int key, int scancode, int action, int mods);
    static void scrollCallback(GLFWwindow* win, double xoffset, double yoffset);
};

} // namespace scop
