# N-Body Gravity Simulation

![N-Body Simulation](nbody.png)

A real-time 2D N-body gravity simulator in C with SDL2, featuring Newtonian physics, collision detection, and beautiful visual effects.

## Features

- **Realistic Physics**: Newtonian gravity with semi-implicit Euler integration
- **Collision Detection**: Bodies merge with momentum conservation
- **Beautiful Visuals**: Glowing particles with motion trails and starfield background
- **Interactive Controls**: Spawn, delete, zoom, and pan
- **Energy Tracking**: Real-time kinetic and potential energy display
- **60 FPS**: Smooth animation with VSync

## Prerequisites

Before running, you need:

- **GCC** (MinGW on Windows)
- **SDL2** development libraries
- **Make** (optional, for easier building)

### Installing SDL2

**Linux (Ubuntu/Debian):**
```bash
sudo apt-get update
sudo apt-get install libsdl2-dev gcc make
```

**Linux (Fedora/RHEL):**
```bash
sudo dnf install SDL2-devel gcc make
```

**macOS:**
```bash
brew install sdl2
```

**Windows (MinGW):**
1. Download SDL2 development libraries from [libsdl.org](https://www.libsdl.org/download-2.0.php)
2. Extract to your MinGW directory
3. Or use the included setup in the repo

## Building and Running

### Quick Start (Linux/macOS)

```bash
git clone https://github.com/shaxntanu/NBody-Simulation-C.git
cd NBody-Simulation-C
make
./nbody
```

### Windows (MinGW)

```bash
git clone https://github.com/shaxntanu/NBody-Simulation-C.git
cd NBody-Simulation-C
gcc -Wall -Wextra -O3 -std=c11 -c main.c physics.c render.c input.c util.c
gcc main.o physics.o render.o input.o util.o -o nbody.exe -lmingw32 -lSDL2main -lSDL2 -lm
nbody.exe
```

## Controls

| Action | Control |
|--------|---------|
| Spawn body with velocity | Left Click + Drag |
| Delete nearest body | Right Click |
| Zoom in/out | Mouse Wheel |
| Pan camera | WASD |
| Pause/unpause | Space |
| Reset simulation | R |
| Toggle energy display | E |
| Quit | ESC |

## How It Works

The simulation calculates gravitational forces between all bodies using Newton's law:

```
F = G × (m₁ × m₂) / r²
```

Each frame:
1. Compute forces between all pairs of bodies (O(N²))
2. Update velocities using calculated accelerations
3. Update positions using new velocities (semi-implicit Euler)
4. Detect and handle collisions with momentum conservation
5. Render with motion trails and glow effects

## Project Structure

```
├── main.c      - Main loop, initialization, frame timing
├── physics.c   - Force calculation, integration, collisions
├── render.c    - SDL2 rendering, trails, camera system
├── input.c     - Event handling, user interaction
├── util.c      - Scene initialization helpers
├── body.h      - Body structure definition
├── physics.h   - Physics function declarations
├── render.h    - Rendering function declarations
├── input.h     - Input handling declarations
├── util.h      - Utility function declarations
└── Makefile    - Build configuration
```

## Customization

Edit constants in header files:
- `G` in `physics.h` - Gravitational constant
- `EPSILON` in `physics.h` - Softening factor
- `PHYSICS_DT` in `main.c` - Timestep
- `WINDOW_WIDTH/HEIGHT` in `render.h` - Resolution

## Performance

- Handles 200+ bodies at 60 FPS on modern hardware
- O(N²) complexity for force calculations
- Optimized with squared distance calculations
- Fixed timestep physics for stability

## License

Free to use and modify.

## Credits

Built with [SDL2](https://www.libsdl.org/)
