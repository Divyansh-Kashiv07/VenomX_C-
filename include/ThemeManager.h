// =============================================================================
// ThemeManager.h — Visual theme system (color palettes)
// =============================================================================
// The game supports multiple visual themes that change ALL colors at once.
// Each theme is a struct containing colors for every game element (snake,
// food, background, text, etc.). The player can switch themes from Settings.
//
// Three built-in themes:
//   1. CRIMSON VENOM (default) — Deep black + blood red, modern aggressive
//   2. NEON VENOM — Dark background, neon green, glowing effects
//   3. CLASSIC RETRO — Green-on-black, old-school Snake vibes
//
// CONCEPT: struct as a data container
//   A struct groups related values together. Theme is just a collection of
//   Color values — no logic, just data. This keeps color definitions separate
//   from game logic (separation of concerns!).
// =============================================================================

#pragma once

#include "raylib.h"
#include <string>
#include <vector>

// A Theme is a complete color palette for the entire game
struct Theme {
    std::string name;           // Display name (e.g. "Crimson Venom")

    // Background & grid
    Color background;           // Window clear color
    Color gridLine;             // Grid line color
    Color gridBg;               // Grid background color

    // Snake
    Color snakeHead;            // Snake head color
    Color snakeBody;            // Snake body segments color

    // Food & power-ups
    Color food;                 // Food color
    Color powerUpSpeed;         // Speed boost power-up
    Color powerUpMultiplier;    // Score multiplier power-up
    Color powerUpShrink;        // Shrink power-up

    // Obstacles
    Color obstacle;             // Static obstacle color

    // UI / HUD
    Color textPrimary;          // Main text color
    Color textSecondary;        // Dimmer text (descriptions, hints)
    Color accent;               // Highlighted/selected items
    Color hudBackground;        // HUD bar background

    // Background effects
    Color circleGlow1;          // Animated circle ring 1
    Color circleGlow2;          // Animated circle ring 2
    Color circleGlow3;          // Animated circle ring 3
    Color particleColor;        // Flow field particle color

    // Vortex-specific HSL settings
    int vortexBaseHue;          // Base hue for vortex particles (0-360)
    int vortexRangeHue;         // Hue variation range
};

class ThemeManager {
public:
    // -------------------------------------------------------------------------
    // Constructor — Sets up built-in themes, selects default
    // -------------------------------------------------------------------------
    ThemeManager();

    // -------------------------------------------------------------------------
    // GetTheme — Returns the currently active theme
    // -------------------------------------------------------------------------
    const Theme& GetTheme() const;

    // -------------------------------------------------------------------------
    // NextTheme — Cycle to the next theme (wraps around)
    // -------------------------------------------------------------------------
    void NextTheme();

    // -------------------------------------------------------------------------
    // GetThemeName — Returns the name of the current theme
    // -------------------------------------------------------------------------
    std::string GetThemeName() const;

    // -------------------------------------------------------------------------
    // GetThemeIndex — Returns the index of the current theme
    // -------------------------------------------------------------------------
    int GetThemeIndex() const;

private:
    std::vector<Theme> themes;   // All available themes
    int currentIndex;             // Index of the active theme
};
