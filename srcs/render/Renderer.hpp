#pragma once

#include "mesh/Mesh.hpp"

namespace scop {

// Owns the GPU buffers for one mesh (VAO/VBO/EBO) and issues the draw call.
class Renderer {
public:
    Renderer() = default;
    ~Renderer();

    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    // Upload a mesh once. Safe to call again to replace the current mesh.
    void upload(const Mesh& mesh);
    // Draw the uploaded mesh (assumes a shader is already in use).
    void draw() const;

private:
    unsigned int _vao = 0;
    unsigned int _vbo = 0;
    unsigned int _ebo = 0;
    int _indexCount = 0;

    void destroy();
};

} // namespace scop
