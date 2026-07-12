#pragma once

#include "render/Shader.hpp"

#include <string>
#include <vector>

namespace scop {

// One line of HUD text with its colour.
struct HudLine {
    std::string text;
    float r, g, b;
};

// Bonus-only 2D overlay: renders text via a hand-built 8x8 bitmap-font atlas
// (public-domain font8x8), drawn as textured quads in an orthographic screen
// space. Used to show the toggle states in a translucent panel.
class Hud {
public:
    Hud();
    ~Hud();

    Hud(const Hud&) = delete;
    Hud& operator=(const Hud&) = delete;

    // Draw `lines` stacked in a panel anchored to the bottom-right corner.
    void draw(const std::vector<HudLine>& lines, int viewW, int viewH) const;

private:
    Shader _shader;
    unsigned int _vao = 0;
    unsigned int _vbo = 0;
    unsigned int _fontTex = 0;

    void buildFontAtlas();
    // Upload an interleaved (x,y,u,v) array and draw it as triangles.
    void drawQuads(const std::vector<float>& verts) const;
};

} // namespace scop
