#include "render/Shader.hpp"

#include "render/OpenGL.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace scop {

std::string Shader::readFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open())
        throw std::runtime_error("cannot open shader file: " + path);
    std::stringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

unsigned int Shader::compile(unsigned int type, const std::string& src,
                             const std::string& label) {
    unsigned int shader = glCreateShader(type);
    const char* csrc = src.c_str();
    glShaderSource(shader, 1, &csrc, nullptr);
    glCompileShader(shader);

    int ok = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        int len = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &len);
        std::vector<char> log(len > 1 ? len : 1, '\0');
        glGetShaderInfoLog(shader, len, nullptr, log.data());
        glDeleteShader(shader);
        throw std::runtime_error("failed to compile " + label + " shader:\n" + log.data());
    }
    return shader;
}

Shader::Shader(const std::string& vertPath, const std::string& fragPath) {
    // Read both files before allocating GL objects. Then explicitly release the
    // vertex shader if fragment compilation throws, keeping construction
    // exception-safe even though this object's destructor would not run yet.
    std::string vertSource = readFile(vertPath);
    std::string fragSource = readFile(fragPath);
    unsigned int vert = compile(GL_VERTEX_SHADER, vertSource, "vertex");
    unsigned int frag = 0;
    try {
        frag = compile(GL_FRAGMENT_SHADER, fragSource, "fragment");
    } catch (...) {
        glDeleteShader(vert);
        throw;
    }

    _program = glCreateProgram();
    glAttachShader(_program, vert);
    glAttachShader(_program, frag);
    glLinkProgram(_program);

    int ok = 0;
    glGetProgramiv(_program, GL_LINK_STATUS, &ok);
    if (!ok) {
        int len = 0;
        glGetProgramiv(_program, GL_INFO_LOG_LENGTH, &len);
        std::vector<char> log(len > 1 ? len : 1, '\0');
        glGetProgramInfoLog(_program, len, nullptr, log.data());
        glDeleteProgram(_program);
        glDeleteShader(vert);
        glDeleteShader(frag);
        throw std::runtime_error(std::string("failed to link shader program:\n") + log.data());
    }

    // Shaders are linked into the program; the individual objects are no longer needed.
    glDeleteShader(vert);
    glDeleteShader(frag);
}

Shader::~Shader() {
    if (_program)
        glDeleteProgram(_program);
}

void Shader::use() const {
    glUseProgram(_program);
}

int Shader::location(const char* name) const {
    return glGetUniformLocation(_program, name);
}

void Shader::setMat4(const char* name, const Mat4& m) const {
    // GL_FALSE: our matrices are already column-major, so no transpose.
    glUniformMatrix4fv(location(name), 1, GL_FALSE, m.data());
}

void Shader::setFloat(const char* name, float v) const {
    glUniform1f(location(name), v);
}

void Shader::setInt(const char* name, int v) const {
    glUniform1i(location(name), v);
}

void Shader::setVec3(const char* name, float x, float y, float z) const {
    glUniform3f(location(name), x, y, z);
}

} // namespace scop
