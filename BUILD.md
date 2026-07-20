# VenomX — Build Guide

A step-by-step guide for building VenomX. Written for someone who knows
C++ basics but hasn't used CMake or build tools before.

---

## 📋 Prerequisites

Before you can build VenomX, install these free tools:

### 1. CMake (Build System)
- **Download**: https://cmake.org/download/
- Choose "Windows x64 Installer"
- **IMPORTANT**: During installation, check ✅ "Add CMake to the system PATH"
- Verify: Open Command Prompt and type `cmake --version`

### 2. MinGW-w64 (C++ Compiler)
- **Easiest option**: Install via [WinLibs](https://winlibs.com/)
  - Download the latest "Release" → "UCRT" → "Win64" ZIP
  - Extract to `C:\mingw64`
  - Add `C:\mingw64\bin` to your system PATH
- Verify: Open Command Prompt and type `g++ --version`

### 3. Git
- **Download**: https://git-scm.com/download/win
- Install with default settings
- Verify: Open Command Prompt and type `git --version`

### 4. VS Code (Optional, for Development)
- **Download**: https://code.visualstudio.com/
- Install extensions: "C/C++" and "CMake Tools"

---

## 🔧 Debug Build (For Development)

Use this while you're working on the code. It compiles faster and
includes debug information for finding bugs.

### Using Command Prompt

```
# 1. Open Command Prompt
# 2. Navigate to the project folder
cd "C:\Users\hp\OneDrive\Desktop\VenomX C++"

# 3. Configure CMake (only needed ONCE, or when you change CMakeLists.txt)
#    First time: this downloads raylib (~1 minute)
cmake -S . -B build -G "MinGW Makefiles"

# 4. Build the project
cmake --build build

# 5. Run the game
build\VenomX.exe
```

### Using VS Code

1. Open the project folder in VS Code
2. Install the "CMake Tools" extension
3. Press `Ctrl+Shift+P` → type "CMake: Configure"
4. Select "GCC" or "MinGW" as the compiler
5. Press `F7` to build
6. Press `Shift+F5` to run

### After Making Code Changes

Just run step 4 again — CMake only recompiles changed files:
```
cmake --build build
```

---

## 🚀 Release Build (For Distribution)

Use this to create the final version that you'll submit or share.
Release builds are optimized (faster) and don't show a console window.

### Option A: Use the Package Script (Easiest)

```
# Just double-click package.bat, or run:
package.bat
```

This automatically:
1. Configures a Release build
2. Compiles the optimized executable
3. Creates a `VenomX_Release/` folder with everything needed

### Option B: Manual Steps

```
# 1. Configure Release build
cmake -S . -B build_release -DCMAKE_BUILD_TYPE=Release -G "MinGW Makefiles"

# 2. Build
cmake --build build_release

# 3. The optimized .exe is at:
#    build_release\VenomX.exe
#    (assets/ folder is automatically copied next to it)
```

---

## 📦 Creating the Portable Folder

The `VenomX_Release/` folder (created by `package.bat`) contains:

```
VenomX_Release/
├── VenomX.exe        ← The game (double-click to play!)
├── assets/           ← Sounds, fonts, etc.
│   ├── sounds/
│   └── fonts/
└── README.txt        ← Quick instructions
```

**To share**: ZIP this entire folder and send it. The recipient just
unzips and double-clicks `VenomX.exe` — no installation needed!

---

## 💿 Creating the Windows Installer

For a professional installer (like a real game), use Inno Setup:

### Step 1: Install Inno Setup
- Download from: https://jrsoftware.org/isdl.php
- Install with default settings

### Step 2: Build the Release First
```
package.bat
```

### Step 3: Compile the Installer
- **GUI method**: Open `installer.iss` in Inno Setup → click "Compile"
- **Command line**: `iscc installer.iss`

### Step 4: Find the Installer
The output file is at:
```
Output\VenomX_Setup.exe
```

This single file installs VenomX on any Windows PC with:
- Start Menu shortcut
- Optional Desktop shortcut
- Uninstaller (via Add/Remove Programs)

---

## 📍 Where Files End Up

| What | Location |
|------|----------|
| Debug .exe | `build\VenomX.exe` |
| Release .exe | `build_release\VenomX.exe` |
| Portable folder | `VenomX_Release\` |
| Installer | `Output\VenomX_Setup.exe` |
| Leaderboard file | `assets\scores.txt` (created when you get a high score) |

---

## ❓ Troubleshooting

### "cmake is not recognized"
→ CMake is not in your PATH. Reinstall and check "Add to PATH"

### "'g++' is not recognized"
→ MinGW is not in your PATH. Add `C:\mingw64\bin` to system PATH

### "git is not recognized"
→ Git is not installed or not in PATH

### Build fails with "raylib" errors
→ Make sure you have an internet connection (CMake downloads raylib)
→ Try deleting the `build` folder and running cmake again

### Game can't find assets
→ Make sure the `assets/` folder is next to the .exe file
→ CMake copies it automatically, but if you moved the .exe, copy assets too

### No sound
→ The game runs without sounds. Place .wav/.mp3 files in `assets/sounds/`
→ See `assets/sounds/README.md` for details
