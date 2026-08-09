#include "bonus/Background.hpp"

#include "render/OpenGL.hpp"

namespace scop {

Background::Background()
    : _shader("shaders/bonus/background.vert", "shaders/bonus/background.frag") {
    glGenVertexArrays(1, &_vao);
}

Background::~Background() {
    if (_vao)
        glDeleteVertexArrays(1, &_vao);
}

void Background::draw(float time, float amount, float aspect) const {
    if (amount <= 0.001f)
        return;

    // Backdrop: no depth (always behind), alpha-blended so it fades in, and
    // forced back to FILL in case the object left polygon mode on LINE.
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    _shader.use();
    _shader.setFloat("uTime", time);
    _shader.setFloat("uSynthMix", amount);
    _shader.setFloat("uAspect", aspect);

    glBindVertexArray(_vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);

    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
}

} // namespace scop
