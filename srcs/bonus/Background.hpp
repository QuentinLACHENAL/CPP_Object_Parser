#pragma once

#include "render/Shader.hpp"

namespace scop {

// Bonus-only animated synthwave backdrop (gradient sky + retro sun + scrolling
// neon grid), drawn as a fullscreen triangle before the object. Fades in with
// the synthwave amount; a no-op when that amount is ~0.
class Background {
public:
    Background();
    ~Background();

    Background(const Background&) = delete;
    Background& operator=(const Background&) = delete;

    void draw(float time, float amount, float aspect) const;

private:
    Shader _shader;
    unsigned int _vao = 0; // empty VAO required by the core profile for the draw
};

} // namespace scop
