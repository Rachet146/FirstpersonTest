# FirstpersonTest

A simple raycaster written in C++ with SDL3, built from scratch as a learning project.

The window is split in two: on the left, a top-down 2D view of the map with the player and their rays; on the right, the first-person 3D view generated from those rays.

## Features

- 10×10 tile map with solid walls
- Player movement and rotation
- Collision between the player and the walls
- Field of view of 60° cast as a fan of rays
- Each ray stops at the first wall it hits
- 3D projection: wall height is inversely proportional to distance
- Distance-based shading: closer walls are brighter

## Controls

| Key | Action |
|-----|--------|
| W | Move forward |
| S | Move backward |
| A | Turn left |
| D | Turn right |

## How it works

1. **Rays.** The player casts a fan of rays across their field of view. Each ray steps along its path, converts its position to a map cell (`floor(position / 32)`) and stops when it enters a solid tile.
2. **Distance.** The distance from the player to the hit point is calculated with the Pythagorean theorem.
3. **Projection.** Each ray becomes a vertical strip on the right half of the screen. Its height is `k / distance`, so a wall twice as far away looks half as tall. The strip is centered vertically on the screen.
4. **Shading.** The strip's brightness is `1 / (1 + distance * 0.01)`, which keeps the color between 0 and 255 and makes distant walls darker.

## Building

Requirements:

- A C++ compiler
- CMake
- SDL3 

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

## Project structure

```
SimpleRaycast.cpp   Main program: map, rays, player and 3D view
classes/            Small engine built on top of SDL3 (You can see more about them in mMyFirstengine repo)
                    (Window, Timer, Input, Rectangle, Line, Vector2, Collision...)
CMakeLists.txt      Build configuration
```

## Roadmap

- [ ] Fix the fisheye effect (DONE)
- [ ] Replace per-pixel ray stepping with grid DDA
- [ ] Shade vertical and horizontal wall faces differently
- [ ] Handle rays that don't hit any wall
- [ ] Textured walls
