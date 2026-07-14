# scop

A small OpenGL program that loads a `.obj` 3D model and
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

| Key / Input | Action                                                            |
|-------------|--------                                                           |
| `L`         | Toggle flat lighting |
| `B`         | Toggle non-stretched (triplanar) texture — visible once `T` is on |
| `Y`         | Synthwave mode: neon rim + glitch + backdrop + music |
| `Space`     | Toggle auto-rotation |
| `P`         | Toggle wireframe |
| `R`         | Reset the camera |
| `+` / `-`   | Rotation speed |
| Mouse drag  | Orbit the camera |
| Mouse wheel | Zoom |

A bottom-right overlay shows the current state of every toggle (green = active).

## Memory / leak testing

`scop`'s own memory is RAII-managed (every GL object has a destructor that calls
`glDelete*`, and the mesh/parser use standard containers), so it does not leak.

**Always quit with `ESC`, not `Ctrl-C` or `kill`** — a clean exit is what runs
the destructors. If you interrupt the process, the GL objects are never released
and valgrind will (correctly) report them as lost.

### 1. Prove our memory management is clean (no GL involved)

Passing a bad path makes `scop` fail during parsing, before any window or GL
context exists — so the report is 100% our own code:

```sh
valgrind --leak-check=full ./scop does_not_exist.obj
# => definitely lost: 0 bytes / indirectly lost: 0 bytes
```

### 2. Full run with a window

A real OpenGL program links GLFW, the Wayland/X11 client, the GPU driver and the
window-decoration font stack (fontconfig/pango/...). Those libraries make
one-time allocations they never free — they show up in valgrind but are **not**
our code. `scop.supp` filters exactly those out:

```sh
valgrind --leak-check=full --suppressions=scop.supp ./scop resources/42.obj
# ... then press ESC to quit
# => definitely lost: 0 bytes / indirectly lost: 0 bytes
```

Without the suppression file, every remaining "lost" block has a backtrace
inside `glfwCreateWindow`, `libwayland` or `libfontconfig` — never inside
`scop::`. The residual "possibly lost" blocks are the GPU driver's worker
threads, not leaks.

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
- `scop.supp` — valgrind suppressions for third-party (non-scop) leaks.
