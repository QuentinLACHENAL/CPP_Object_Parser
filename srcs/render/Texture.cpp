#include "render/Texture.hpp"

#include "render/OpenGL.hpp"

#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <vector>

namespace scop {

namespace {

// Little-endian readers: BMP integers are always little-endian on disk, so we
// assemble them by hand instead of trusting the host layout.
uint32_t rd32(const unsigned char* p) {
    return static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) | (static_cast<uint32_t>(p[3]) << 24);
}

uint16_t rd16(const unsigned char* p) {
    return static_cast<uint16_t>(p[0] | (p[1] << 8));
}

// Parse a 24-bit uncompressed BMP into a tightly-packed RGB buffer.
// BMP stores rows bottom-to-top in BGR with each row padded to 4 bytes; GL
// wants v=0 at the bottom too, so keeping the file's row order is correct.
std::vector<unsigned char> loadBmp24(const std::string& path, int& outW, int& outH) {
    std::ifstream file(path, std::ios::binary);
    if (!file)
        throw std::runtime_error("cannot open texture file: " + path);

    unsigned char header[54];
    if (!file.read(reinterpret_cast<char*>(header), sizeof(header)))
        throw std::runtime_error("texture: truncated BMP header: " + path);
    if (header[0] != 'B' || header[1] != 'M')
        throw std::runtime_error("texture: not a BMP file: " + path);

    uint32_t dataOffset = rd32(&header[10]);
    uint32_t dibSize    = rd32(&header[14]);
    int32_t  width      = static_cast<int32_t>(rd32(&header[18]));
    int32_t  height     = static_cast<int32_t>(rd32(&header[22]));
    uint16_t bpp        = rd16(&header[28]);
    uint32_t compression= rd32(&header[30]);

    if (dibSize < 40)
        throw std::runtime_error("texture: unsupported BMP header size: " + path);
    if (bpp != 24 || compression != 0)
        throw std::runtime_error("texture: only 24-bit uncompressed BMP supported: " + path);
    if (width <= 0 || height == 0)
        throw std::runtime_error("texture: invalid BMP dimensions: " + path);

    bool topDown = height < 0;           // negative height => rows top-to-bottom
    int h = topDown ? -height : height;
    int w = width;

    const int rowStride = ((w * 3) + 3) & ~3; // padded to a 4-byte boundary
    std::vector<unsigned char> raw(static_cast<std::size_t>(rowStride) * h);

    file.seekg(dataOffset, std::ios::beg);
    if (!file.read(reinterpret_cast<char*>(raw.data()), static_cast<std::streamsize>(raw.size())))
        throw std::runtime_error("texture: truncated BMP pixel data: " + path);

    std::vector<unsigned char> rgb(static_cast<std::size_t>(w) * h * 3);
    for (int y = 0; y < h; ++y) {
        // Emit rows bottom-to-top (GL's convention). For a top-down BMP the
        // stored order is reversed, so read the matching source row.
        int srcRow = topDown ? (h - 1 - y) : y;
        const unsigned char* src = &raw[static_cast<std::size_t>(srcRow) * rowStride];
        unsigned char* dst = &rgb[static_cast<std::size_t>(y) * w * 3];
        for (int x = 0; x < w; ++x) {
            dst[x * 3 + 0] = src[x * 3 + 2]; // R <- B
            dst[x * 3 + 1] = src[x * 3 + 1]; // G
            dst[x * 3 + 2] = src[x * 3 + 0]; // B <- R
        }
    }

    outW = w;
    outH = h;
    return rgb;
}

} // namespace

Texture::Texture(const std::string& path) {
    std::vector<unsigned char> pixels = loadBmp24(path, _width, _height);

    glGenTextures(1, &_id);
    glBindTexture(GL_TEXTURE_2D, _id);

    // Row data is tightly packed (we stripped BMP padding above).
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, _width, _height, 0,
                 GL_RGB, GL_UNSIGNED_BYTE, pixels.data());
    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, 0);
}

Texture::~Texture() {
    if (_id)
        glDeleteTextures(1, &_id);
}

void Texture::bind(unsigned int unit) const {
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, _id);
}

} // namespace scop
