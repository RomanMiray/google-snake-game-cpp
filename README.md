# 🐍 Google Snake Game — C++

<p align="center">
  <strong>A recreation of Google's Snake Game, built from scratch in modern C++20 using SDL3.</strong>
  <br>
  Focused on game architecture, rendering, input handling, audio, and fundamental game systems.
</p>

<p align="center">
  ![C++20](https://img.shields.io/badge/C++-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
  ![SDL3](https://img.shields.io/badge/SDL-3-1B3A5C?style=for-the-badge)
  ![CMake](https://img.shields.io/badge/CMake-3.21+-064F8C?style=for-the-badge&logo=cmake&logoColor=white)
  ![Platform](https://img.shields.io/badge/Platform-macOS-lightgrey?style=for-the-badge&logo=apple&logoColor=white)
  ![Status](https://img.shields.io/badge/Status-In_Development-orange?style=for-the-badge)
</p>

---

## Overview

Google Snake Game is a C++ recreation of the classic browser game, built using SDL3 without relying on an existing game engine.

The project focuses on recreating the original gameplay while implementing the underlying systems independently.

Rather than putting everything into a single game loop, the codebase is organized into separate modules responsible for application lifecycle, rendering, input, game logic, audio, and resource management.

The goal is to combine a clean C++ architecture with a responsive and visually polished gameplay experience.

## Features

- **Grid-based gameplay** — tile-based world with a checkerboard-style playing field.
- **Snake movement** — discrete grid movement with buffered directional input.
- **Smooth animation** — interpolated rendering between movement steps.
- **Food generation** — randomized food placement with occupied-cell validation.
- **Collision detection** — wall and self-collision handling.
- **Dynamic growth** — snake length increases when food is collected.
- **Game states** — start, gameplay, game over, and restart.
- **Audio system** — sound effects and background music.
- **Font rendering** — custom font loading and text rendering.
- **Texture rendering** — image loading and SDL texture management.
- **Input management** — centralized keyboard and mouse event handling.

---

## How It Works

### 1. Game Loop

The application uses a continuous game loop with delta-time calculation.

Each iteration processes input, updates gameplay logic, and renders the current frame.

The elapsed time between frames is passed into the update stage, allowing time-dependent logic to remain independent of rendering frequency.

### 2. Snake Movement

Snake movement is based on a fixed grid rather than continuous world coordinates.

A time accumulator determines when the snake advances to its next cell.

```cpp
move_accumulator += delta_time;

while (move_accumulator >= seconds_per_move)
{
    // Advance the snake by one grid cell.

    move_accumulator -= seconds_per_move;
}
```

The current movement interval is `0.10` seconds per cell.

Directional input is buffered, allowing upcoming turns to be processed while preventing invalid reverse directions.

### 3. Smooth Rendering

Although gameplay movement is grid-based, visual movement is interpolated between positions.

```cpp
position = previous_position +
    (current_position - previous_position) * interpolation;
```

The interpolation factor is derived from the movement accumulator.

This preserves deterministic grid-based gameplay while providing smooth visual movement.

### 4. Food Generation

When the snake collects food:

1. Food collision is detected using grid coordinates.
2. A new random position is generated.
3. The position is checked against every snake segment.
4. Occupied positions are rejected.
5. The snake grows during its next movement update.

### 5. Collision Detection

Two primary collision types are handled:

- **Wall collision:** detects when the snake leaves the playing field.
- **Self collision:** detects when the head overlaps another segment of the snake.

Either condition transitions the game into its game-over state.

### 6. Audio & UI

The audio and font systems are separated from the main gameplay implementation.

Sound effects can be triggered by gameplay events, while background music is managed independently.

Font rendering provides the foundation for displaying scores, menu text, instructions, and other interface elements.

---

## Tech Stack

| Technology | Purpose |
|---|---|
| **C++20** | Main programming language |
| **SDL3** | Window management, rendering, and event handling |
| **SDL3_image** | Texture loading and image handling |
| **SDL3_ttf** | Font loading and text rendering |
| **SDL3_mixer** | Audio playback and sound effects |
| **CMake** | Build system |
| **STL** | Containers, memory management, and random generation |

---

## Building

### Requirements

- C++20 compatible compiler.
- CMake 3.21 or newer.
- SDL3.
- SDL3_image.
- SDL3_ttf.
- SDL3_mixer.

### Clone

```bash
git clone https://github.com/RomanMiray/google-snake-game-cpp.git

cd google-snake-game-cpp
```

### Configure

```bash
cmake -S . -B build
```

### Build

```bash
cmake --build build
```

### Run

```bash
./SnakeGame
```

Run the executable from the repository root so that relative asset paths resolve correctly.
