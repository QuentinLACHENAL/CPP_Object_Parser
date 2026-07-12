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
make          # mandatory: builds ./scop
make bonus    # bonus:     builds ./scop_bonus (separate binary)
make re       # rebuild from scratch
make clean    # remove object files
make fclean   # remove objects and binaries
```

Requires: a C++17 compiler, `GLFW`, and OpenGL (`libGL`).
On Arch Linux: `sudo pacman -S glfw`.
The bonus binary also links the vendored **miniaudio** (audio) — no extra system
package needed.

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

### Bonus (`./scop_bonus`)

| Key / Input | Action |
|-------------|--------|
| `L` | Toggle flat lighting |
| `B` | Toggle non-stretched (triplanar) texture — visible once `T` is on |
| `Y` | Synthwave mode: neon rim + glitch + backdrop + music |
| `Space` | Toggle auto-rotation |
| `P` | Toggle wireframe |
| `R` | Reset the camera |
| `+` / `-` | Rotation speed |
| Mouse drag | Orbit the camera |
| Mouse wheel | Zoom |

A bottom-right overlay shows the current state of every toggle (green = active).

## Project layout

- `srcs/` — hand-written C++: `math/` (Vec, Mat4), `mesh/` (OBJ parser, mesh),
  `render/` (Window, Shader, Renderer, Camera, Texture), and `App`.
- `srcs/bonus/` — bonus-only code: `Audio`, `Background`, `Hud` (compiled only by
  `make bonus`, under `-DBONUS`).
- `shaders/` — GLSL loaded at runtime by our own shader code (`bonus/` variants
  add lighting, triplanar and the synthwave effects).
- `assets/` — texture (`texture.bmp`) and the bonus soundtrack (`audio/`).
- `includes/glad`, `vendor/` — vendored third-party: glad (GL loader),
  miniaudio (audio), font8x8 (HUD font).
- `resources/` — test `.obj` models.
