#include "render/Window.hpp"

#include <stdexcept>

namespace scop {

Window::Window(int width, int height, const std::string& title)
    : _width(width), _height(height) {
    if (!glfwInit())
        throw std::runtime_error("failed to initialize GLFW");

    // Request an OpenGL 3.3 core context (modern, shader-based pipeline).
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE); // harmless on Linux, needed on macOS

    _window = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
    if (!_window) {
        glfwTerminate();
        throw std::runtime_error("failed to create GLFW window");
    }

    glfwMakeContextCurrent(_window);

    // Load the modern OpenGL function pointers from the driver. Every gl* call
    // beyond OpenGL 1.1 is a driver-provided address that glad resolves here.
    // Nothing GL-modern may be called before this line.
    if (!gladLoadGL(glfwGetProcAddress)) {
        glfwDestroyWindow(_window);
        glfwTerminate();
        throw std::runtime_error("failed to load OpenGL via glad");
    }

    glfwSwapInterval(1); // vsync

    // Store `this` so the static C callbacks can reach the instance.
    glfwSetWindowUserPointer(_window, this);
    glfwSetFramebufferSizeCallback(_window, framebufferSizeCallback);
    glfwSetKeyCallback(_window, keyCallback);
    glfwSetScrollCallback(_window, scrollCallback);

    glViewport(0, 0, width, height);
    glEnable(GL_DEPTH_TEST); // hidden-surface removal (graded: "hidden sides")
}

Window::~Window() {
    if (_window)
        glfwDestroyWindow(_window);
    glfwTerminate();
}

bool Window::shouldClose() const {
    return glfwWindowShouldClose(_window);
}

void Window::pollEvents() const {
    glfwPollEvents();
}

void Window::swapBuffers() const {
    glfwSwapBuffers(_window);
}

bool Window::isMinimized() const {
    if (glfwGetWindowAttrib(_window, GLFW_ICONIFIED))
        return true;
    int w = 0, h = 0;
    glfwGetFramebufferSize(_window, &w, &h);
    return w == 0 || h == 0;
}

void Window::waitEvents() const {
    glfwWaitEvents();
}

bool Window::isKeyPressed(int key) const {
    return glfwGetKey(_window, key) == GLFW_PRESS;
}

bool Window::consumeKeyPress(int key) {
    auto it = _justPressed.find(key);
    if (it == _justPressed.end())
        return false;
    _justPressed.erase(it);
    return true;
}

void Window::mousePos(double& x, double& y) const {
    glfwGetCursorPos(_window, &x, &y);
}

bool Window::isMouseButtonPressed(int button) const {
    return glfwGetMouseButton(_window, button) == GLFW_PRESS;
}

double Window::consumeScrollY() {
    double s = _scrollY;
    _scrollY = 0.0;
    return s;
}

void Window::framebufferSizeCallback(GLFWwindow* win, int w, int h) {
    auto* self = static_cast<Window*>(glfwGetWindowUserPointer(win));
    if (self) {
        self->_width = w;
        self->_height = h;
    }
    glViewport(0, 0, w, h);
}

void Window::keyCallback(GLFWwindow* win, int key, int /*scancode*/, int action, int /*mods*/) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(win, GLFW_TRUE);

    auto* self = static_cast<Window*>(glfwGetWindowUserPointer(win));
    if (self && action == GLFW_PRESS)
        self->_justPressed.insert(key);
}

void Window::scrollCallback(GLFWwindow* win, double /*xoffset*/, double yoffset) {
    auto* self = static_cast<Window*>(glfwGetWindowUserPointer(win));
    if (self)
        self->_scrollY += yoffset;
}

} // namespace scop
