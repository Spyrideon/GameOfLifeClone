# Conway's Game of Life (OpenGL edition)

Yet another Game of Life clone, because the internet clearly didn't have enough of those. 🦠

Written in C++ with OpenGL 3.3 Core, mostly as an excuse to learn OpenGL and watch little squares live, die and occasionally form a glider.

<img width="1001" height="258" alt="GameOfLife-Screenshot" src="https://github.com/user-attachments/assets/0d279409-5adf-4c94-8050-f937dfe10a57" />

## What's this about?

Conway's Game of Life is a "zero-player game": you set up some cells, hit go, and then they make all their own life decisions. Every generation, each cell checks its 8 neighbours:

- **Fewer than 2 neighbours:** dies of loneliness
- **2 or 3 neighbours:** chills and survives
- **More than 3 neighbours:** dies of overcrowding
- **Dead cell with exactly 3 neighbours:** comes back to life. Don't ask how.

Simple rules, surprisingly chaotic results.

## Features

- A 100×100 grid that starts with random cells, so there's chaos from second one
- Draw or erase cells with the mouse while the simulation runs (or pause it)
- Pan and zoom around the grid
- Rendering done on the GPU: the grid is uploaded as a texture and drawn on a single quad

## Controls

| Input | What it does |
|---|---|
| Left click | Paint cells (add or remove, depending on mode) |
| `A` | Draw mode: add cells |
| `R` | Draw mode: remove cells |
| Right / middle mouse drag | Pan around |
| Mouse wheel | Zoom in and out (towards the cursor) |
| `F` | Reset the view to fit the whole grid |
| `Space` | Pause / resume |
| `Esc` | Quit |

## Building it

You need CMake (3.20+), a C++17 compiler and an internet connection on the first configure, since GLFW gets downloaded automatically. glad is already in `external/`. I use CLion with MinGW on Windows, so that's the "tested" setup (loosely speaking).

```bash
git clone https://github.com/Spyrideon/GameOfLifeClone.git
cd GameOfLifeClone
mkdir build && cd build
cmake ..
cmake --build .
```

Run the executable from inside the build folder, because the shaders are loaded from `../src/shader/`. Yes, that's a bit hacky. It's on the list.

## Built with

- C++17
- OpenGL 3.3 Core
- [GLFW](https://www.glfw.org/) for the window and input
- [glad](https://glad.dav1d.de/) for loading OpenGL functions
- CMake

## What's next

- **An infinite grid**, so the gliders can finally escape
- Probably more stuff whenever I feel like it
