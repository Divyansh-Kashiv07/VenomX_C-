@echo off
REM =============================================================================
REM VenomX — Package Script for Windows
REM =============================================================================
REM This script builds the Release version of VenomX and packages everything
REM into a portable folder (VenomX_Release/) that can be zipped and shared.
REM
REM PREREQUISITES:
REM   - CMake must be installed and in your PATH
REM   - MinGW-w64 (g++) must be installed and in your PATH
REM   - Git must be installed (for FetchContent to download raylib)
REM
REM HOW TO RUN:
REM   1. Open Command Prompt or PowerShell
REM   2. Navigate to the project root folder
REM   3. Run: package.bat
REM =============================================================================

echo ============================================
echo   VenomX — Release Build and Packaging
echo ============================================
echo.

REM --- Step 1: Configure the Release build ---
echo [1/4] Configuring CMake Release build...
cmake -S . -B build_release -DCMAKE_BUILD_TYPE=Release -G "MinGW Makefiles"
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: CMake configuration failed!
    echo Make sure CMake and MinGW are installed and in your PATH.
    pause
    exit /b 1
)
echo Configuration successful!
echo.

REM --- Step 2: Build the project ---
echo [2/4] Building VenomX (Release mode)...
cmake --build build_release --config Release
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: Build failed!
    echo Check the error messages above for details.
    pause
    exit /b 1
)
echo Build successful!
echo.

REM --- Step 3: Create the release folder ---
echo [3/4] Creating VenomX_Release folder...

REM Remove old release folder if it exists
if exist VenomX_Release rmdir /s /q VenomX_Release

REM Create fresh folder structure
mkdir VenomX_Release

REM Copy the executable
copy build_release\VenomX.exe VenomX_Release\VenomX.exe

REM Copy assets folder
xcopy /E /I /Q assets VenomX_Release\assets

REM Create a simple README for the release
(
echo ============================================
echo   VenomX - Snake Game
echo   Version 1.0
echo ============================================
echo.
echo HOW TO PLAY:
echo   1. Double-click VenomX.exe to start
echo   2. Use Arrow Keys or WASD to move the snake
echo   3. Eat food to grow and score points
echo   4. Avoid walls, your own tail, and obstacles!
echo.
echo CONTROLS:
echo   Arrow Keys / WASD  — Move the snake
echo   ESC / P             — Pause
echo   ENTER               — Select menu items
echo.
echo POWER-UPS:
echo   [S] Speed Boost     — Snake moves faster
echo   [X] Score Multiplier — 2x points for food
echo   [-] Shrink           — Snake gets shorter
echo.
echo SOUND FILES:
echo   Place .wav/.mp3 files in assets/sounds/ folder
echo   See assets/sounds/README.md for details
echo.
echo Created as a B.Tech IT project
echo Built with C++ and raylib
echo ============================================
) > VenomX_Release\README.txt

echo Release folder created!
echo.

REM --- Step 4: Summary ---
echo [4/4] Done!
echo.
echo ============================================
echo   Release package ready at: VenomX_Release\
echo ============================================
echo.
echo Contents:
echo   VenomX_Release\VenomX.exe      — The game
echo   VenomX_Release\assets\         — Game assets
echo   VenomX_Release\README.txt      — Instructions
echo.
echo You can now:
echo   1. ZIP the VenomX_Release folder to share it
echo   2. OR run installer.iss with Inno Setup to create an installer
echo.
pause
