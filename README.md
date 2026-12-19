# SurvivalAI

A reinforcement learning simulation built in **C++** using **Raylib**, exploring the **Q-learning** algorithm in a grid-based survival environment.

## Overview

SurvivalAI is a learning-focused project designed to visualize how an autonomous agent interacts with a dynamic environment, learns from rewards and penalties, and optimizes its survival strategy over time through Q-learning.

## Project Structure

```text
SurvivalAI/
├── src/
│   ├── Config.h           # Shared world dimensions and Q-table constants
│   ├── main.cpp           # Application entry point and main simulation loop
│   ├── Environment.h/cpp  # World grid, dynamic food respawn, episode resets, and relative state calculation
│   ├── Agent.h/cpp        # Q-table storage, learning hyperparameters, position/respawn, and movement logic
│   └── Renderer.h/cpp     # Real-time 2D rendering using Raylib
├── CMakeLists.txt         # CMake build configuration
├── LICENSE                # Project license
└── README.md              # Project documentation
```

## Architecture

The codebase is modularized into three core components:

- **`Environment` (`src/Environment.h`, `src/Environment.cpp`)**: Manages the simulation world, grid state, rewards, penalties, and environmental rules.
- **`Agent` (`src/Agent.h`, `src/Agent.cpp`)**: Implements the Q-learning decision-making logic, state-action value updates, and exploration/exploitation behavior.
- **`Renderer` (`src/Renderer.h`, `src/Renderer.cpp`)**: Handles real-time 2D visualization of the environment and the agent's actions using Raylib.

## Prerequisites

- **C++ Compiler** supporting C++17 or later (GCC, Clang, or MSVC)
- **CMake** (3.15 or higher)
- **Raylib** installed on your system (or configured via CMake)

## Building & Running

1. **Clone the repository:**
   ```bash
   git clone https://github.com/dustuk/SurvivalAI.git
   cd SurvivalAI
   ```

2. **Configure and build with CMake:**
   ```bash
   cmake -B build
   cmake --build build
   ```

3. **Run the simulation:**
   ```bash
   ./build/SurvivalAI
   ```

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
