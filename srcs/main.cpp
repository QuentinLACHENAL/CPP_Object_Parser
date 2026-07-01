#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <iostream>

// Skeleton: open an OpenGL 3.3 core window and run a bare clear loop.
// The real pipeline (math, parser, shaders, renderer) will be built on top.
int main() {
    if (!glfwInit()) {
        std::cerr << "scop: error: failed to initialize GLFW\n";
        return 1;
    }

    // Request an OpenGL 3.3 core context (modern, shader-based pipeline).
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);

    GLFWwindow* window = glfwCreateWindow(1280, 720, "scop", nullptr, nullptr);
    if (!window) {
        std::cerr << "scop: error: failed to create GLFW window\n";
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);

    // Load the modern OpenGL function pointers from the driver. Nothing
    // GL-modern may be called before this line.
    if (!gladLoadGL(glfwGetProcAddress)) {
        std::cerr << "scop: error: failed to load OpenGL via glad\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }
    glfwSwapInterval(1); // vsync

    while (!glfwWindowShouldClose(window)) {
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, GLFW_TRUE);

        glClearColor(0.10f, 0.10f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
