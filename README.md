# Snake Game (Terminal)

Terminal-based Snake game written in modern C++ with CMake build support.

## Features
- Full terminal game loop using raw input mode
- Arrow / WASD movement
- Growing snake and food placement
- Score, level, speed increase
- Pause, restart, quit controls
- High score saved to `highscore.txt`

## Build Instructions

```bash
cd /home/welbio/project/Snake_Game
mkdir -p build
cd build
cmake ..
cmake --build .
```

## Run

```bash
./build/SnakeGame
```

## Controls
- `W`, `A`, `S`, `D` or arrow keys: move the snake
- `P`: pause / resume
- `R`: restart after game over
- `Q`: quit
