<div align="center">

# VenomX

**A Modern, Highly Polished C++ Snake Experience**

![C++](https://img.shields.io/badge/C++-17-blue.svg)
![Raylib](https://img.shields.io/badge/Raylib-5.0-red.svg)
![CMake](https://img.shields.io/badge/CMake-Build-success)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey)

</div>

VenomX is a complete visual overhaul of the classic Snake game, built in pure C++ using the [raylib](https://www.raylib.com/) framework. It transforms the retro grid-based game into a stunning, fluid, and highly interactive modern experience featuring 3D physics, procedural backgrounds, and glassmorphic UI.

---

## ✨ Features

- **Modern Visuals**: The snake is rendered as a smooth, continuous 3D-shaded gradient rather than blocky pixels. The food is a stylized, pulsing apple.
- **3D Ballpit Loading Screen**: An immersive pre-game loading sequence featuring a fully simulated 3D physics ballpit (low gravity, high friction) with real-time sphere collisions.
- **Procedural Silk Background**: A dynamic gameplay backdrop driven by layered sine waves to emulate smooth, flowing ribbons that react to the active theme.
- **Glassmorphic UI**: Interactive menus with animated rainbow borders, hover effects, and complete mouse + keyboard navigation.
- **Dynamic Themes**: Switch between multiple stunning color palettes on the fly, including **Crimson Venom** (Red & Black), **Neon**, and **Retro**. All background effects seamlessly adapt to the selected theme.
- **Borderless Fullscreen**: Automatically scales to your monitor's native resolution, calculating the optimal grid size dynamically for a perfect fit. (Toggle with `F11`).
- **Live Scoring HUD**: Subway Surfers-style floating score text with animated juice and pop effects when collecting food.

## 🚀 Getting Started

### Prerequisites

1. **C++ Compiler**: 
   - Windows: MinGW (GCC) or MSVC
   - macOS: Clang (via Xcode Command Line Tools)
   - Linux: GCC
2. **CMake** (v3.10 or higher)

*(Note: Raylib is fetched automatically by CMake! You do not need to install it manually.)*

### Build Instructions

```bash
# 1. Clone the repository
git clone https://github.com/yourusername/VenomX.git
cd VenomX

# 2. Create a build directory
mkdir build
cd build

# 3. Generate build files
cmake ..

# 4. Compile the game
cmake --build .

# 5. Run it!
./VenomX
```

## 🎮 How to Play

- **Navigation**: Use the `Arrow Keys` or `W A S D` to navigate the menus and control the snake.
- **Select**: Use the `Mouse`, `Enter`, or `Space` to click menu options.
- **Pause**: Press `P` or `ESC` during gameplay to pause.
- **Fullscreen Toggle**: Press `F11` to switch between borderless windowed mode and fullscreen.

Eat the apples to grow longer and increase your score. Watch out for the obstacles scattered across the map, and avoid biting your own tail!

## 🛠️ Architecture & Technologies

- **Language**: C++17
- **Graphics/Audio**: [raylib 5.0](https://github.com/raysan5/raylib)
- **Build System**: CMake (with `FetchContent` for automated dependency management)
- **Physics**: Custom 3D sphere-collision math integrated directly for the loading screen.

## 🤝 Contributing

Contributions, issues, and feature requests are welcome!
Feel free to check out the [issues page](https://github.com/yourusername/VenomX/issues).

## 📝 License

This project is open-source and available under the [MIT License](LICENSE).
