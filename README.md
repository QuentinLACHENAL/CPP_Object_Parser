*This project has been created as part of the 42 curriculum by qlachena.*

# SCOP

## Description

SCOP is a C++17/OpenGL 3.3 application that parses a Wavefront `.obj` file and
renders the resulting model in perspective. The object is centered at the
origin, rotates automatically around its central Y axis, and can also be
rotated and translated interactively on X, Y, and Z.

Every triangle receives a distinct grayscale shade. A dedicated input toggles
between those facet colors and a cheerful kitten/unicorn texture through a
smooth, reversible transition. Hidden surfaces are handled with a depth buffer.

The OBJ parser, vector/matrix math, shader loader and 24-bit BMP loader are
implemented in this repository. In the evaluated `scop` and `scop_bonus`
binaries, GLFW is the only external library and is used for window,
OpenGL-context and input-event management. OpenGL entry points come directly
from the platform's `libGL`; no third-party function loader is embedded.

## Instructions

Run these commands from the repository root.

Check for the dependencies (a C++17 compiler, GLFW 3 and OpenGL 3.3) and
install them if they are missing, on Debian or Ubuntu, with one command:

```sh
make deps
```

Build and run the mandatory application:

```sh
make
./scop resources/42.obj
```

Other useful commands:

```sh
make bonus    # build ./scop_bonus with the visual extras
make clean    # remove object files
make fclean   # remove object files and binaries
make re       # rebuild the mandatory application from scratch
```

Exactly one `.obj` path is required. Missing, unreadable, or invalid geometry is
reported on standard error and exits with status 1 before a window is created.

## Controls

| Input | Action |
|---|---|
| `W` / `S` | Translate +Y / -Y |
| `A` / `D` | Translate -X / +X |
| `Q` / `E` | Translate -Z / +Z |
| `Up` / `Down` | Rotate +X / -X around the object's center |
| `Left` / `Right` | Rotate -Y / +Y around the object's center |
| `Z` / `X` | Rotate +Z / -Z around the object's center |
| `T` | Toggle facet colors / texture with a smooth fade |
| `Space` | Pause or resume automatic Y-axis rotation |
| `R` | Reset object translation and rotation |
| `Esc` | Quit |

### Bonus controls

The bonus binary keeps the mandatory controls and adds:

| Input | Action |
|---|---|
| `L` | Toggle flat lighting |
| `B` | Toggle triplanar, non-stretched texturing |
| `Y` | Toggle synthwave visual effects and backdrop |
| `P` | Toggle wireframe rendering |
| `+` / `-` | Change automatic rotation speed |
| Left mouse drag | Orbit the camera |
| Mouse wheel | Zoom |

A bottom-right HUD reports the active bonus modes. Its text uses the
public-domain `font8x8` glyph table in `vendor/`, which is pixel data only.

## Technical choices

- Column-major matrices and column vectors match OpenGL's uniform layout.
- Each simple OBJ face, including concave and slightly non-coplanar polygons,
  is projected on its dominant plane and triangulated with ear clipping. The
  triangles retain their original 3D coordinates and are expanded for flat
  per-facet colors and normals.
- The object's bounding-box midpoint becomes its local origin, so all three
  rotations share a stable visual pivot even on unevenly tessellated models.
- Adaptive planar UVs use the model's two largest dimensions so its broad faces
  show the full mandatory texture; the bonus shader can switch to triplanar
  projection to limit stretching on differently oriented faces.
- The mandatory and bonus binaries link the same libraries: GLFW and libGL.

## Project layout

- `srcs/math/`: hand-written vectors and matrices.
- `srcs/mesh/`: OBJ parsing and renderable mesh construction.
- `srcs/render/`: window, camera, shader, texture and GPU-buffer wrappers.
- `srcs/bonus/`: the synthwave backdrop and the HUD overlay.
- `shaders/`: GLSL programs loaded by the application's own shader loader.
- `assets/animal_texture.bmp`: generated kitten/unicorn texture, decoded by the
  application's own BMP loader.
- `resources/`: the 42 logo and the two teapots provided with the subject.
- `vendor/`: the `font8x8` glyph table used by the bonus HUD.

## Resources

Classic references used for the project:

- [OpenGL 3.3 Core Profile specification](https://registry.khronos.org/OpenGL/specs/gl/glspec33.core.pdf)
- [OpenGL rendering pipeline overview](https://www.khronos.org/opengl/wiki/Rendering_Pipeline_Overview)
- [GLFW documentation](https://www.glfw.org/docs/latest/)
- [Library of Congress: Wavefront OBJ file format](https://www.loc.gov/preservation/digital/formats/fdd/fdd000507.shtml)

AI tools were used to compare subject versions 4 and 5, audit the existing
implementation against the new requirements, assist with code and testing,
and generate the source artwork for `assets/animal_texture.bmp`. The
project author remains responsible for reviewing, understanding and defending
the resulting technical choices and implementation.
