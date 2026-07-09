# scop

A small OpenGL program (42 mini-project) that loads a `.obj` 3D model and
displays it in perspective, spinning on its central axis, colored per facet,
movable on 3 axes, with a smooth color ⇄ texture toggle.

Matrices, `.obj` parsing, shader loading and image (BMP) loading are all written
by hand. The only external library is **GLFW**, used solely for window creation
and event handling (as the subject allows). OpenGL functions are loaded via a
vendored **glad** loader.

## Build

```sh
make          # builds ./scop
make re       # rebuild from scratch
make clean    # remove object files
make fclean   # remove objects and binaries
```

Requires: a C++17 compiler, `GLFW`, and OpenGL (`libGL`).
On Arch Linux: `sudo pacman -S glfw`.

## Run

```sh
./scop path/to/model.obj
# e.g.
./scop resources/42.obj
./scop resources/teapot.obj
```

## Controls

| Key | Action |
|-----|--------|
| `W` / `S` | Move +Y / −Y |
| `A` / `D` | Move −X / +X |
| `Q` / `E` | Move −Z / +Z |
| `T` | Toggle color ⇄ texture (smooth fade) |
| `ESC` | Quit |

## Project layout

- `srcs/` — hand-written C++: `math/` (Vec, Mat4), `mesh/` (OBJ parser, mesh),
  `render/` (Window, Shader, Renderer, Camera, Texture), and `App`.
- `shaders/` — GLSL loaded at runtime by our own shader code.
- `assets/` — the texture (`texture.bmp`).
- `includes/glad`, `vendor/` — vendored third-party: glad (GL loader).
- `resources/` — test `.obj` models.
