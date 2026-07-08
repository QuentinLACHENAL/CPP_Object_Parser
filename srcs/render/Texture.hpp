#pragma once

#include <string>

namespace scop {

// Hand-written texture: parses a 24-bit uncompressed BMP ourselves (no image
// library, as required) and uploads it to a GL texture object. RAII: the GL
// texture is released in the destructor.
class Texture {
public:
    // Loads and uploads the BMP at `path`. Throws std::runtime_error with a
    // clear message on any read/format error. Needs a live GL context.
    explicit Texture(const std::string& path);
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    // Bind on the given texture unit (default 0) for the next draw call.
    void bind(unsigned int unit = 0) const;

    int width() const { return _width; }
    int height() const { return _height; }

private:
    unsigned int _id = 0;
    int _width = 0;
    int _height = 0;
};

} // namespace scop
