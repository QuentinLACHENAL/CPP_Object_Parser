#include "render/Window.hpp"

#include <glad/gl.h>

#include <iostream>

int main() {
    try {
        scop::Window window(1280, 720, "scop");
        while (!window.shouldClose()) {
            glClearColor(0.10f, 0.10f, 0.12f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            window.pollEvents();
            window.swapBuffers();
        }
    } catch (const std::exception& e) {
        std::cerr << "scop: error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
