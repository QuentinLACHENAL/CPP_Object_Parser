/* Single translation unit that compiles the miniaudio implementation.
 * Kept apart (like glad) so the huge third-party header is built once with
 * relaxed flags and never pollutes our strict C++ objects. MUSIC=1 build only. */
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"
