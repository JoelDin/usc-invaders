# USC Invaders

A 3D take on the classic *Space Invaders*, written from scratch in **C++ and modern OpenGL 3.3 (core profile)**.

> **Class project.** This was the final project for the **Computer Graphics** (*Computación Gráfica*) course
> at the **Universidade de Santiago de Compostela (USC)**, academic year 2024/2025.
> Authors: **Joel Míguez Castelo** and **Diego Nores García**.

<p align="center">
  <img src="docs/start_screen.jpg" alt="Start screen" width="320">
</p>

| Isometric camera | Third-person camera |
|:---:|:---:|
| ![Isometric view](docs/screenshot_isometric.png) | ![Third-person view](docs/screenshot_third_person.png) |

---

## Table of contents

- [Features](#features)
- [How to build](#how-to-build)
- [How to run](#how-to-run)
- [How to play](#how-to-play)
- [How it was made](#how-it-was-made)
- [Project structure](#project-structure)
- [Known limitations](#known-limitations)
- [Third-party code](#third-party-code)

---

## Features

- Full 3D scene rendered with OpenGL 3.3 core profile and GLSL shaders.
- Player ship modelled in **Blender** and four different voxel invaders made in **MagicaVoxel**, loaded from `.obj`/`.mtl` files.
- Space **skybox** built with a cube map.
- Directional diffuse lighting.
- **Three cameras**: isometric (orthographic), first person and third person (perspective).
- **Two control modes**: straight movement (classic arcade feel) or free movement with turning.
- **Three difficulty levels** that change the number, size and speed of the enemies, how often they shoot and your fire rate.
- Projectiles from both sides, **AABB collision detection** (bullet vs. ship, bullet vs. invader and bullet vs. bullet).
- Start, *Game Over* and *You Win* screens, plus ASCII-art menus in the terminal.

---

## How to build

The game was developed and tested on **Linux**. It uses CMake and needs a C++11 compiler and an OpenGL 3.3 capable GPU/driver.

### 1. Install the dependencies

| Dependency | Ubuntu / Debian | Fedora |
|---|---|---|
| Compiler + CMake | `sudo apt install build-essential cmake git` | `sudo dnf install gcc-c++ cmake git` |
| GLFW 3 | `sudo apt install libglfw3-dev` | `sudo dnf install glfw-devel` |
| GLM | `sudo apt install libglm-dev` | `sudo dnf install glm-devel` |

GLFW and GLM are **optional**: if CMake cannot find them on the system, it downloads them automatically with
`FetchContent` (in that case GLFW is compiled from source, so the X11/Wayland development headers are needed).
The OpenGL loader (**glad**) and the single-header libraries (**stb_image**, **tinyobjloader**) are already included in
`external/`, so there is nothing else to install.

### 2. Compile

```bash
git clone https://github.com/JoelDin/usc-invaders.git
cd usc-invaders
cmake -S . -B build
cmake --build build -j
```

The executable is created at `build/usc_invaders`. After linking, CMake copies the `shaders/` and `assets/`
folders next to the executable.

---

## How to run

```bash
./build/usc_invaders
```

All the resources are located relative to the executable, so it can be launched from **any directory**.

The game starts in the **terminal**, so run it from one:

1. Press <kbd>Enter</kbd> on the title screen and again after reading the controls.
2. Choose the movement mode: `1` = straight movement, `2` = movement with turns.
3. Choose the difficulty: `1` = easy, `2` = medium, `3` = hard.

After that the game window opens (it uses the resolution of your main monitor) showing the start screen.
Press <kbd>E</kbd> to start playing.

---

## How to play

Destroy every invader before one of their red lasers hits you. Your ship fires blue lasers. Lasers from opposite
sides cancel each other out when they collide, so you can also shoot down incoming fire.

### Controls

| Key | Action |
|---|---|
| <kbd>W</kbd> / <kbd>S</kbd> | Move forward / backward |
| <kbd>A</kbd> / <kbd>D</kbd> | *Straight mode*: move left / right — *Turning mode*: rotate the ship |
| <kbd>Space</kbd> | Shoot |
| <kbd>1</kbd> | First-person camera |
| <kbd>2</kbd> | Third-person camera |
| <kbd>3</kbd> | Isometric camera (default) |
| <kbd>Q</kbd> | Show / hide the FPS counter (printed in the terminal) |
| <kbd>E</kbd> | Start the game from the start screen |
| <kbd>F</kbd> | Leave the *Game Over* / *You Win* screen |
| <kbd>Esc</kbd> | Close the game |

### Movement modes

- **Straight movement** – the ship always faces the invaders. <kbd>A</kbd>/<kbd>D</kbd> slide it sideways.
  You can only shoot while the ship is facing forward, i.e. not while strafing.
- **Movement with turns** – <kbd>A</kbd>/<kbd>D</kbd> rotate the ship and <kbd>W</kbd>/<kbd>S</kbd> move it in the
  direction it is facing. You can shoot in any direction. Best enjoyed with the first or third-person camera.

The ship cannot leave the playing area.

### Difficulty levels

| | Easy | Medium | Hard |
|---|:---:|:---:|:---:|
| Invaders | 4 | 6 | 8 |
| Invader size | big | medium | small |
| Invader speed | slow | medium | fast |
| Each invader shoots every | 2 s | 1 s | 0.5 s |
| Your fire cooldown | 0.1 s | 0.3 s | 0.4 s |
| Ship speed | fast | medium | slow |

### End of the game

- If an enemy laser hits your ship you see the **Game Over** screen.
- If you destroy all the invaders you see the **You Win** screen.

Press <kbd>F</kbd> on either screen to close the window. The result is also printed in the terminal.

---

## How it was made

### Tools and libraries

| Purpose | Tool |
|---|---|
| Language / build | C++11, CMake |
| Window, context and input | [GLFW 3](https://www.glfw.org/) |
| OpenGL function loading | [glad](https://github.com/Dav1dde/glad) (OpenGL 3.3 core) |
| Math (vectors, matrices) | [GLM](https://github.com/g-truc/glm) |
| `.obj` / `.mtl` loading | [tinyobjloader](https://github.com/tinyobjloader/tinyobjloader) |
| Image loading | [stb_image](https://github.com/nothings/stb) |
| 3D models | Blender (ship), MagicaVoxel (invaders) |

### Game loop

`main()` first shows the terminal menus, then creates the GLFW window and the OpenGL context, compiles the shaders,
loads every texture and model and enters the main loop. Each frame it:

1. Reads the keyboard (`procesarInput` for shooting, `myTeclado` for movement, cameras and screens).
2. Computes the *delta time* since the previous frame (`actualizarTiempo`).
3. Moves the ship with that delta time and clamps it inside the play area (`actualizarMovimiento`).
4. Draws the scene (`dibujarEscena`): skybox, ship, invaders and projectiles, or a full-screen
   start / game-over / win screen depending on the game state.
5. Moves the projectiles and checks the collisions (`actualizarProyectiles`).
6. Swaps the buffers and polls the window events.

### Rendering

- **Shaders** (`shaders/`): `shader.vert`/`shader.frag` are used for all the objects. The vertex shader transforms
  positions with the `model`, `view` and `projection` matrices and the normals with the normal matrix
  (`transpose(inverse(model))`). The fragment shader computes **Lambert diffuse lighting** from a white directional
  light, and the color comes either from a uniform or from a texture (`useTexture`). Lighting can be disabled per
  object (`noLuz`) so the lasers and screens show their texture at full brightness.
- **Models**: `cargarObj` uses tinyobjloader to read the `.obj` and its `.mtl`. Faces are triangulated and turned into an
  interleaved vertex buffer (position, color, normal, UV) uploaded to a VAO/VBO/EBO. The MagicaVoxel models use a
  256×1 **palette texture**: each face's UV coordinate picks its color from that palette, which is sampled with
  nearest filtering.
- **Skybox**: a cube of 36 vertices textured with a `GL_TEXTURE_CUBE_MAP` built from six images
  (`right`, `left`, `top`, `bottom`, `front`, `back`). It is drawn first, with depth writes disabled and
  the translation removed from the view matrix, so it always stays "infinitely" far away.
- **Projectiles and screens** are textured cubes: a long thin cube for each laser (blue for the player, red for
  the invaders) and a flat cube in front of a fixed camera for the start, *Game Over* and *You Win* screens.
- **Cameras** (`configurarCamara`):
  - *Isometric*: orthographic projection (`glm::ortho`) looking at the play area from above and behind.
  - *First person*: perspective projection with the eye placed in the ship.
  - *Third person*: perspective projection with the eye slightly behind and above the ship.
  The first and third-person cameras follow the ship's rotation in the turning mode.
- The viewport and aspect ratio are updated in the framebuffer resize callback.

### Gameplay logic

- **Enemies** are stored in an array of `Enemigo` structs (position, speed, scale, alive flag, model and last shot time).
  They move from side to side, bouncing at the limits of the arena, and each one fires a red laser at a fixed interval
  that depends on the difficulty.
- **Projectiles** are kept in a `std::vector<Proyectil>` with position, direction, speed, owner (player or enemy) and
  texture. They move every frame using the delta time and are disabled when they hit something or leave the arena.
- **Collisions** use axis-aligned bounding boxes (`Hitbox`, `calcularHitbox`, `colisionAABB`) built from each
  object's position and scale. A player laser destroys an invader, an enemy laser ends the game, and two lasers from
  different owners destroy each other.
- **Game states** are handled with a few flags: start screen → playing → *Game Over* or *You Win*.

### Resource paths

When the game starts it finds the folder that contains the executable (`/proc/self/exe` on Linux, `argv[0]`
otherwise) and builds every path from there (`ruta("shaders/shader.vert")`, `ruta("assets/models/nave.obj")`, ...).
CMake copies `shaders/` and `assets/` into the build folder after each build, so the game does not depend on the
current working directory.

---

## Project structure

```
.
├── CMakeLists.txt          # Build script (finds or downloads GLFW and GLM, builds glad)
├── src/
│   ├── main.cpp            # The whole game: loop, rendering, input, cameras, collisions, menus
│   ├── lecturaShader_0_9.h # Reads, compiles and links GLSL shaders
│   └── dibujar.h           # Vertex arrays of basic geometry used during the course
├── shaders/
│   ├── shader.vert / .frag # Main shaders (transformations, lighting, textures)
│   └── skybox.vert / .frag # Cube map skybox
├── assets/
│   ├── models/             # Ship (.obj/.mtl) and invaders (.obj/.mtl + palette .png)
│   └── textures/           # Skybox faces, lasers and start / game over / win screens
├── external/
│   ├── glad/               # OpenGL 3.3 core loader (glad.c, glad.h, khrplatform.h)
│   ├── stb_image.h
│   └── tiny_obj_loader.h
└── docs/                   # Images used in this README
```

---

## Known limitations

- Developed and tested on Linux only. macOS would need `GLFW_OPENGL_FORWARD_COMPAT`, and Windows has not been tested.
- The invaders move a fixed distance per frame, so their speed depends on the frame rate.
- <kbd>Q</kbd> is read every frame, so holding it down toggles the FPS counter several times.
- The menus (title, movement mode and difficulty) are shown in the terminal, not in the game window.
- The source code and its comments are written in Spanish.

---

## Third-party code

The following libraries are included or downloaded by the build; each one keeps its own license:

- [GLFW](https://www.glfw.org/) – zlib/libpng license
- [GLM](https://github.com/g-truc/glm) – MIT license
- [glad](https://github.com/Dav1dde/glad) – MIT license (the generated files are public domain / Apache 2.0 for the Khronos specification)
- [stb_image](https://github.com/nothings/stb) – public domain / MIT
- [tinyobjloader](https://github.com/tinyobjloader/tinyobjloader) – MIT license
