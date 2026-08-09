#pragma once

// On Linux, libGL exposes the OpenGL entry points declared by the system
// headers. Request the extension/core prototypes directly so the project does
// not need a generated third-party loader such as GLAD.
#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#endif
#include <GL/gl.h>
