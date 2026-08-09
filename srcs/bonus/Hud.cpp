#include "bonus/Hud.hpp"

#include "font8x8_basic.h" // char font8x8_basic[128][8], public domain
#include "render/OpenGL.hpp"

#include <algorithm>
#include <cstddef>

namespace scop {

namespace {
constexpr int kGlyph = 8;        // glyph size in texels
constexpr int kCols = 16;        // atlas layout: 16 x 8 glyphs = 128 chars
constexpr int kRows = 8;
constexpr int kAtlasW = kCols * kGlyph; // 128
constexpr int kAtlasH = kRows * kGlyph; // 64
constexpr float kScale = 2.0f;   // screen pixels per font texel
constexpr float kAdvance = kGlyph * kScale;
constexpr float kMargin = 14.0f;
constexpr float kGap = 5.0f;
constexpr float kPad = 8.0f;

// Append two triangles (6 vertices, each x,y,u,v) for one quad.
void pushQuad(std::vector<float>& v, float x0, float y0, float x1, float y1,
              float u0, float v0, float u1, float v1) {
    const float q[6][4] = {
        {x0, y0, u0, v1}, {x1, y0, u1, v1}, {x1, y1, u1, v0},
        {x0, y0, u0, v1}, {x1, y1, u1, v0}, {x0, y1, u0, v0},
    };
    for (auto& p : q) {
        v.push_back(p[0]); v.push_back(p[1]); v.push_back(p[2]); v.push_back(p[3]);
    }
}

// Build the vertices for one text string, top-left glyph at (x, yTop).
void buildText(std::vector<float>& v, const std::string& text, float x, float yTop) {
    float gh = kGlyph * kScale;
    for (std::size_t i = 0; i < text.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(text[i]);
        if (c >= 128) c = '?';
        if (c == ' ') continue; // empty glyph, skip
        int col = c % kCols;
        int row = c / kCols;
        float u0 = static_cast<float>(col) / kCols;
        float u1 = static_cast<float>(col + 1) / kCols;
        float v0 = static_cast<float>(row) / kRows; // atlas row 0 = glyph top
        float v1 = static_cast<float>(row + 1) / kRows;
        float x0 = x + static_cast<float>(i) * kAdvance;
        pushQuad(v, x0, yTop - gh, x0 + kGlyph * kScale, yTop, u0, v0, u1, v1);
    }
}
} // namespace

Hud::Hud() : _shader("shaders/bonus/hud.vert", "shaders/bonus/hud.frag") {
    buildFontAtlas();

    glGenVertexArrays(1, &_vao);
    glGenBuffers(1, &_vbo);
    glBindVertexArray(_vao);
    glBindBuffer(GL_ARRAY_BUFFER, _vbo);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                          reinterpret_cast<void*>(0));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                          reinterpret_cast<void*>(2 * sizeof(float)));
    glBindVertexArray(0);
}

Hud::~Hud() {
    if (_fontTex) glDeleteTextures(1, &_fontTex);
    if (_vbo) glDeleteBuffers(1, &_vbo);
    if (_vao) glDeleteVertexArrays(1, &_vao);
}

void Hud::buildFontAtlas() {
    std::vector<unsigned char> atlas(static_cast<std::size_t>(kAtlasW) * kAtlasH, 0);
    for (int c = 0; c < 128; ++c) {
        int cx = (c % kCols) * kGlyph;
        int cy = (c / kCols) * kGlyph;
        for (int gy = 0; gy < kGlyph; ++gy) {
            unsigned char bits = static_cast<unsigned char>(font8x8_basic[c][gy]);
            for (int gx = 0; gx < kGlyph; ++gx) {
                if (bits & (1u << gx)) // font8x8: bit 0 = leftmost pixel
                    atlas[static_cast<std::size_t>(cy + gy) * kAtlasW + (cx + gx)] = 255;
            }
        }
    }

    glGenTextures(1, &_fontTex);
    glBindTexture(GL_TEXTURE_2D, _fontTex);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, kAtlasW, kAtlasH, 0, GL_RED,
                 GL_UNSIGNED_BYTE, atlas.data());
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_2D, 0);
}

void Hud::drawQuads(const std::vector<float>& verts) const {
    glBindVertexArray(_vao);
    glBindBuffer(GL_ARRAY_BUFFER, _vbo);
    glBufferData(GL_ARRAY_BUFFER,
                 static_cast<GLsizeiptr>(verts.size() * sizeof(float)),
                 verts.data(), GL_DYNAMIC_DRAW);
    glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(verts.size() / 4));
    glBindVertexArray(0);
}

void Hud::draw(const std::vector<HudLine>& lines, int viewW, int viewH) const {
    if (lines.empty())
        return;

    float gh = kGlyph * kScale;
    std::size_t maxLen = 0;
    for (const auto& l : lines)
        maxLen = std::max(maxLen, l.text.size());

    float blockW = static_cast<float>(maxLen) * kAdvance;
    float blockH = lines.size() * gh + (lines.size() - 1) * kGap;
    float originX = static_cast<float>(viewW) - kMargin - blockW;
    float topY = static_cast<float>(viewH) - kMargin;

    // Save the caller's state, then set 2D-overlay state.
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    _shader.use();
    _shader.setFloat("uViewW", static_cast<float>(viewW));
    _shader.setFloat("uViewH", static_cast<float>(viewH));
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, _fontTex);
    _shader.setInt("uFont", 1);

    // Translucent panel behind the text.
    std::vector<float> panel;
    pushQuad(panel, originX - kPad, topY - blockH - kPad,
             static_cast<float>(viewW) - kMargin + kPad, topY + kPad,
             0.0f, 0.0f, 0.0f, 0.0f);
    _shader.setInt("uTextMode", 0);
    _shader.setVec3("uColor", 0.03f, 0.03f, 0.06f);
    _shader.setFloat("uAlpha", 0.6f);
    drawQuads(panel);

    // One draw per line so each keeps its own colour.
    _shader.setInt("uTextMode", 1);
    for (std::size_t i = 0; i < lines.size(); ++i) {
        float yTop = topY - static_cast<float>(i) * (gh + kGap);
        std::vector<float> verts;
        buildText(verts, lines[i].text, originX, yTop);
        if (verts.empty())
            continue;
        _shader.setVec3("uColor", lines[i].r, lines[i].g, lines[i].b);
        _shader.setFloat("uAlpha", 1.0f);
        drawQuads(verts);
    }

    glActiveTexture(GL_TEXTURE0);
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
}

} // namespace scop
