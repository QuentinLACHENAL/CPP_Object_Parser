#pragma once

#include "math/Mat4.hpp"

#include <string>

namespace scop {

// Hand-written GLSL program loader: reads the shader files ourselves, compiles
// and links them (no shader-loading library, as required). Reports compile/link
// errors with the GL info log.
class Shader {
public:
    Shader(const std::string& vertPath, const std::string& fragPath);
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    void use() const;

    void setMat4(const char* name, const Mat4& m) const;
    void setFloat(const char* name, float v) const;
    void setInt(const char* name, int v) const;
    void setVec3(const char* name, float x, float y, float z) const;

private:
    unsigned int _program = 0;

    static std::string readFile(const std::string& path);
    static unsigned int compile(unsigned int type, const std::string& src,
                                const std::string& label);
    int location(const char* name) const;
};

} // namespace scop
