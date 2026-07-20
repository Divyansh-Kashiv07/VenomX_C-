# VenomX — CS Concepts Reference

This document maps each module to the **Computer Science and programming
concepts** it demonstrates. Use this to explain the project to an examiner.

---

## 🎯 Module → Concept Mapping

### 1. `Game.cpp` / `Game.h` — Game Loop & State Machine

| Concept | How It's Used |
|---------|---------------|
| **Game Loop** | `while (!WindowShouldClose()) { Update(); Draw(); }` — the fundamental loop that drives all real-time games |
| **State Machine** | `enum class GameState` + `switch(currentState)` — clean way to manage multiple screens without boolean spaghetti |
| **Composition** | Game "has-a" Snake, Food, PowerUp, etc. — objects contain other objects as members |
| **Delta Time** | `GetFrameTime()` — framerate-independent animation; physics works the same at 30 FPS or 144 FPS |
| **Event-driven Input** | `IsKeyPressed()` vs `IsKeyDown()` — single-press vs continuous input handling |

### 2. `Snake.cpp` / `Snake.h` — Data Structures & Movement

| Concept | How It's Used |
|---------|---------------|
| **std::deque** | Snake body stored as a double-ended queue — efficient push_front (new head) and pop_back (remove tail) |
| **2D Grid Coordinates** | Position as `Vector2{x, y}` on a discrete grid — fundamental to grid-based games |
| **Direction Vectors** | `{1,0}` = right, `{0,-1}` = up — mathematical representation of direction |
| **Collision Detection** | Compare head position with body segments (self-collision) and grid bounds (wall collision) |
| **Reverse Prevention** | Check if new direction + old direction == zero vector — vector math application |

### 3. `Food.cpp` / `Food.h` — Randomization

| Concept | How It's Used |
|---------|---------------|
| **Random Number Generation** | `GetRandomValue(0, CELL_COUNT-1)` — generating random grid positions |
| **Rejection Sampling** | Keep generating random positions until one is valid (not on snake/obstacles) |
| **Trigonometric Animation** | `sin(GetTime())` — smooth pulsing effect using sine wave |

### 4. `PowerUp.cpp` / `PowerUp.h` — Timers & Type Systems

| Concept | How It's Used |
|---------|---------------|
| **Timer-based Events** | Float timers that count up/down with `deltaTime` — spawn timing, effect duration |
| **Enum as Type Discriminator** | `PowerUpType` enum distinguishes between speed/multiplier/shrink |
| **switch/case** | Routing behavior based on power-up type |
| **Multiple Simultaneous Timers** | Spawn timer, lifetime timer, and effect timer running independently |

### 5. `Obstacle.cpp` / `Obstacle.h` — Algorithms

| Concept | How It's Used |
|---------|---------------|
| **Random Placement with Constraints** | Generate positions while respecting safe zones and avoiding overlaps |
| **Distance Calculation** | `dx*dx + dy*dy < r*r` — Euclidean distance check (squared, to avoid expensive sqrt) |
| **std::vector** | Dynamic array of obstacle positions |
| **Boolean Flags** | `enabled` flag to toggle obstacle mode on/off |

### 6. `ScoreManager.cpp` / `ScoreManager.h` — File I/O & Sorting

| Concept | How It's Used |
|---------|---------------|
| **File I/O (ifstream/ofstream)** | Reading and writing the leaderboard to `scores.txt` |
| **Text File Format** | Simple "INITIALS SCORE" per line — human-readable data storage |
| **std::sort with Lambda** | Sorting leaderboard entries by score in descending order |
| **Structs** | `ScoreEntry` groups related data (initials + score) into one unit |
| **Data Persistence** | Scores survive between game sessions via file storage |

### 7. `ThemeManager.cpp` / `ThemeManager.h` — Data-Driven Design

| Concept | How It's Used |
|---------|---------------|
| **Struct as Data Container** | `Theme` struct holds a complete color palette — 20+ named colors |
| **std::vector** | Themes stored in a vector, indexed by `currentIndex` |
| **Modular Color System** | All colors come from the theme — changing theme changes the entire look |
| **Cyclic Iteration** | `(index + 1) % size` — wrapping around to the first theme after the last |

### 8. `AudioManager.cpp` / `AudioManager.h` — Resource Management

| Concept | How It's Used |
|---------|---------------|
| **RAII (Resource Acquisition Is Initialization)** | Load resources in Init(), unload in Shutdown() — prevents memory leaks |
| **Graceful Degradation** | Check `FileExists()` before loading — game works without sound files |
| **Boolean Guards** | `if (eatLoaded) PlaySound(...)` — only use resources that were successfully loaded |
| **Streaming vs Loading** | Sound effects loaded fully into memory; music streamed from file (saves RAM) |

### 9. `Background.cpp` / `Background.h` — Graphics & Math

| Concept | How It's Used |
|---------|---------------|
| **Particle System** | 150 particles with position, velocity, age — classic game effect technique |
| **Flow Field** | `cos(x) + sin(y)` creates a mathematical force field that guides particles |
| **Additive Blending** | `BLEND_ADDITIVE` makes overlapping bright colors glow — neon effect |
| **Parametric Animation** | No keyframes needed — math functions (sin, cos) create infinite smooth animations |
| **Object Pooling** | Particles are reused (reset) instead of created/destroyed — performance optimization |

### 10. `UI.cpp` / `UI.h` — Rendering & UX

| Concept | How It's Used |
|---------|---------------|
| **Text Rendering** | `MeasureText()` for centering, `DrawText()` for display |
| **Layered Rendering** | Draw order: background → grid → objects → HUD → overlays |
| **Fade Transitions** | Alpha blending for smooth screen transitions |
| **Glow Effect** | Drawing text multiple times with offsets and transparency = fake blur/glow |
| **Free Functions** | UI helpers are stateless — no class needed, just input → output |

### 11. `Constants.h` — Software Engineering

| Concept | How It's Used |
|---------|---------------|
| **Named Constants** | `constexpr int CELL_SIZE = 25` instead of magic number `25` scattered everywhere |
| **Single Source of Truth** | All configuration in one file — change once, affects everywhere |
| **constexpr** | Compile-time constants — no runtime cost, type-safe, works with all compilers |

### 12. `GameState.h` — Type Safety

| Concept | How It's Used |
|---------|---------------|
| **enum class** | Scoped enums prevent naming collisions and accidental integer comparisons |
| **State Pattern** | Each enum value represents a distinct application state with its own behavior |

---

## 🏗️ Architectural Concepts

| Concept | Where |
|---------|-------|
| **Separation of Concerns** | Each class handles one thing (Snake handles movement, ScoreManager handles scores) |
| **Composition over Inheritance** | Game "has-a" Snake, not "is-a" Snake — simpler and more flexible |
| **MVC-like Pattern** | Data (Snake, Food) / Logic (Game) / Presentation (UI, ThemeManager) |
| **Modular Header/Source Split** | `.h` files = interface (what), `.cpp` files = implementation (how) |
| **Build System (CMake)** | Automated dependency management, cross-platform compilation |

---

## 📐 Mathematical Concepts

| Concept | Where |
|---------|-------|
| **2D Vectors** | Position and direction as `{x, y}` pairs |
| **Grid ↔ Pixel Conversion** | `pixel = grid * cellSize + offset` — coordinate system transformation |
| **Sine/Cosine Waves** | Pulsing animations, flow field angles, blinking effects |
| **Euclidean Distance** | Safe zone check for obstacle placement |
| **Modular Arithmetic** | Menu wrapping, theme cycling with `% size` |

---

## 🔧 Software Engineering Practices

| Practice | Where |
|----------|-------|
| **Clean Code** | Descriptive names, small functions, consistent style |
| **Comments** | Every function documented with WHAT and WHY |
| **No Magic Numbers** | All values in Constants.h with explanations |
| **Error Handling** | Graceful fallback for missing files |
| **Cross-Platform** | Same code builds on Windows, Linux, macOS |
| **Version Control Ready** | Standard project structure for Git |
