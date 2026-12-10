# 🐍 Google Snake Game — C++

\<p align="center">   \<b>A recreation of Google's Snake Game, built from scratch in C++20 using SDL3.\</b>   \<br/>   A small game project focused on game loop architecture, rendering, input handling, and fundamental game mechanics. \</p>

\<p align="center">   \<img src="[https://img.shields.io/badge/C++-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white](https://img.shields.io/badge/C++-20-00599C?style=for-the-badge\&logo=cplusplus\&logoColor=white)" />   \<img src="[https://img.shields.io/badge/SDL-3-1B3A5C?style=for-the-badge](https://img.shields.io/badge/SDL-3-1B3A5C?style=for-the-badge)" />   \<img src="[https://img.shields.io/badge/CMake-3.21+-064F8C?style=for-the-badge&logo=cmake&logoColor=white](https://img.shields.io/badge/CMake-3.21+-064F8C?style=for-the-badge\&logo=cmake\&logoColor=white)" />   \<img src="[https://img.shields.io/badge/Platform-macOS-lightgrey?style=for-the-badge&logo=apple&logoColor=white](https://img.shields.io/badge/Platform-macOS-lightgrey?style=for-the-badge\&logo=apple\&logoColor=white)" />   \<img src="[https://img.shields.io/badge/Status-In_Development-orange?style=for-the-badge](https://img.shields.io/badge/Status-In_Development-orange?style=for-the-badge)" /> \</p>

---

## Overview

This project is a C++ recreation of the classic Google Snake Game.

The goal is to recreate the familiar gameplay while building the underlying systems independently, rather than relying on an existing game engine.

The project uses SDL3 for window management, rendering, and event handling, with a modular architecture that separates application logic, game mechanics, input processing, and rendering.

The focus is not just on making the game work, but also on understanding how the individual systems interact and how a small game can be structured in modern C++.

## Features

- **Grid-based gameplay** — a tile-based playing field with a checkerboard-style background.
- **Snake movement** — grid-based movement with buffered directional input.
- **Smooth movement** — interpolated rendering between grid positions.
- **Food system** — randomly generated food positions that avoid occupied snake cells.
- **Collision detection** — wall collisions and self-collision detection.
- **Dynamic growth** — the snake increases in length after consuming food.
- **Game states** — start, gameplay, game over, and restart handling.
- **Keyboard controls** — support for both WASD and arrow keys.

## Architecture

The project follows a modular, component-oriented structure. Each major system has its own responsibility, keeping game logic separate from platform-level functionality.

### Application Layer

**Application**

The main entry point of the application lifecycle.

Responsibilities:

- Initialize SDL3.
- Create and manage core application components.
- Run the main game loop.
- Process events, update game state, and render frames.
- Calculate frame delta time.

The application loop follows three main stages:

```cpp
while (running)
{
    process_events();
    update(delta_time);
    render();
}
```

**AppContext**

A shared context that provides access to core application systems.

It currently holds references to:

- Window
- Renderer
- InputManager

This allows game components to access shared systems without manually passing every dependency through multiple layers.

### Core Systems

**Window**

Responsible for creating and managing the SDL window.

**Renderer**

A lightweight abstraction over SDL3's rendering API.

Provides functionality for:

- Clearing the frame.
- Rendering filled rectangles.
- Rendering textures.
- Managing blending modes.
- Presenting the completed frame.

This keeps direct SDL rendering calls centralized rather than spreading them throughout the game logic.

### Game Systems

**Game**

The central gameplay controller.

Responsible for:

- Managing the game state.
- Coordinating the snake, food, and grid.
- Processing gameplay events.
- Checking game-ending conditions.
- Handling game restarts.
- Rendering the game-over screen.

**Snake**

Contains the main movement and collision logic.

The snake's body is represented using `std::deque<SDL_FPoint>`, allowing efficient insertion and removal of segments at opposite ends.

Movement includes:

- Direction management.
- Buffered directional input.
- Prevention of immediate 180-degree turns.
- Body segment movement.
- Dynamic growth.
- Wall and self-collision detection.

**Food**

Handles food positioning and rendering.

Random positions are generated using `std::mt19937` and standard C++ random distributions.

Before accepting a position, the system checks whether it overlaps with any segment of the snake.

**Grid**

Responsible for the visual representation of the playing field.

The grid is rendered using alternating cell colors, creating the checkerboard appearance of the original game.

### Input System

**InputManager**

A centralized input system built around SDL3 events.

It tracks:

- Currently held keys.
- Keys pressed during the current frame.
- Keys released during the current frame.
- Mouse button states.
- Mouse position and movement.

Separating input handling from gameplay logic makes it easier to extend controls without coupling them directly to SDL event processing.

---

## How It Works

### 1. Game Loop

The application uses a continuous game loop with delta-time calculation.

Each iteration processes input, updates gameplay logic, and renders the current state.

The elapsed time between frames is passed into the update stage, allowing time-dependent logic to remain independent of rendering frequency.

### 2. Snake Movement

Snake movement is based on a fixed grid rather than continuous world coordinates.

The movement system uses a time accumulator to determine when the snake should advance to its next cell.

```cpp
move_accumulator += delta_time;

while (move_accumulator >= seconds_per_move)
{
    // Advance the snake by one grid cell.

    move_accumulator -= seconds_per_move;
}
```

The current movement interval is `0.10` seconds per cell.

Directional input is stored in a queue, allowing upcoming turns to be buffered while preventing invalid reverse directions.

### 3. Smooth Rendering

Although the snake moves in discrete grid steps, its visual movement is interpolated.

The renderer calculates an intermediate position between the previous and current body positions:

```cpp
position = previous_position +
    (current_position - previous_position) * interpolation;
```

The interpolation factor is derived from the movement accumulator.

This allows the game to preserve grid-based gameplay while displaying smoother movement between cells.

### 4. Food Generation

When the snake reaches the food position:

1. The collision is detected using grid coordinates.
2. A new random food position is generated.
3. The generated position is checked against every snake segment.
4. If the position is occupied, another position is generated.
5. The snake is marked to grow during its next movement update.

### 5. Collision Detection

The game currently handles two types of collisions:

- **Wall collision:** checks whether the snake's head has moved outside the grid boundaries.
- **Self collision:** checks whether the head occupies the same cell as another segment of the snake.

Either condition ends the current game.

---

## Tech Stack

| Technology     | Purpose                                                  |
| -------------- | -------------------------------------------------------- |
| **C++20**      | Main programming language                                |
| **SDL3**       | Window management, rendering, and event handling         |
| **SDL3_image** | Texture loading and image handling                       |
| **SDL3_ttf**   | Text rendering dependency                                |
| **SDL3_mixer** | Audio dependency                                         |
| **CMake**      | Build system                                             |
| **STL**        | Containers, smart pointers, and random number generation |

The project uses modern C++ features, including:

- `std::unique_ptr` for ownership management.
- `std::deque` for snake body storage.
- `std::unordered_set` for input state tracking.
- `std::mt19937` for random number generation.
- `std::uniform_int_distribution` for random grid positions.

---

## Project Structure

```text
google-snake-game-cpp/
│
├── assets/
│   ├── food_texture.png
│   └── game_over_image.png
│
├── lib/
│   └── SDL libraries
│
├── src/
│   │
│   ├── app/
│   │   ├── application.h
│   │   ├── application.cpp
│   │   └── app_context.h
│   │
│   ├── core/
│   │   ├── colors.h
│   │   ├── renderer.h
│   │   ├── renderer.cpp
│   │   ├── window.h
│   │   └── window.cpp
│   │
│   ├── game/
│   │   ├── game.h
│   │   ├── game.cpp
│   │   ├── snake.h
│   │   ├── snake.cpp
│   │   ├── food.h
│   │   ├── food.cpp
│   │   ├── grid.h
│   │   └── grid.cpp
│   │
│   ├── input/
│   │   ├── input_manager.h
│   │   └── input_manager.cpp
│   │
│   └── main.cpp
│
├── CMakeLists.txt
└── README.md
```

---

## Controls

| Key               | Action                    |
| ----------------- | ------------------------- |
| `W` / `↑`         | Move up                   |
| `S` / `↓`         | Move down                 |
| `A` / `←`         | Move left                 |
| `D` / `→`         | Move right                |
| `Enter` / `Space` | Start or restart the game |

---

## Building

### Requirements

- C++20 compatible compiler.
- CMake 3.21 or newer.
- SDL3.
- SDL3_image.
- SDL3_ttf.
- SDL3_mixer.

The project currently expects SDL libraries and headers to be available through its `lib/` directory and the compiler's include paths.

### Compile

Clone the repository:

```bash
git clone https://github.com/RomanMiray/google-snake-game-cpp.git

cd google-snake-game-cpp
```

Configure the project:

```bash
cmake -S . -B build
```

Build:

```bash
cmake --build build
```

Run:

```bash
./SnakeGame
```

The executable is configured to be generated in the project root directory.

Run the executable from the repository root so that relative asset paths resolve correctly.

---

## Development Status

\<badge color="warning">Work in progress\</badge>

This project is actively being developed. The current implementation establishes the core game architecture and basic Snake gameplay.

Some systems and dependencies are still being developed or integrated.

The codebase is intentionally being built incrementally, with an emphasis on keeping individual systems understandable and maintainable.

---

## License

This project is intended as an independent recreation of Google's Snake Game for educational and development purposes.
