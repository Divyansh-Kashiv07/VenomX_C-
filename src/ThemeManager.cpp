// =============================================================================
// ThemeManager.cpp — Visual theme definitions and switching
// =============================================================================
// Each theme is a carefully chosen color palette. The colors are defined
// using raylib's Color struct: {Red, Green, Blue, Alpha} where each
// component is 0-255.
//
// COLOR DESIGN PHILOSOPHY:
//   Crimson Venom: Deep black + blood red = premium, aggressive, modern
//   Neon Venom:    Dark backgrounds + bright neon accents = high contrast
//   Classic Retro: Green-on-black = nostalgic Snake feel, easy on the eyes
// =============================================================================

#include "ThemeManager.h"

// =============================================================================
// Constructor — Define all built-in themes
// =============================================================================
ThemeManager::ThemeManager() : currentIndex(0) {
    // =========================================================================
    // THEME 1: Crimson Venom (DEFAULT — modern red & black)
    // =========================================================================
    // Premium dark aesthetic with red/crimson accents. Inspired by the user's
    // request for a "modern red and black" color scheme.
    Theme crimson;
    crimson.name = "Crimson Venom";

    // Ultra-dark background with slight purple tint for depth
    crimson.background      = {5, 2, 8, 255};
    crimson.gridLine         = {20, 8, 15, 80};      // Very subtle grid (nearly invisible)
    crimson.gridBg           = {8, 3, 10, 200};      // Near-black play area

    // Snake: bright red head fading to dark body
    crimson.snakeHead        = {220, 30, 30, 255};    // Vivid red
    crimson.snakeBody         = {140, 15, 20, 255};   // Dark red (gradient computed in Draw)

    // Food: apple red — stands out
    crimson.food             = {255, 60, 50, 255};    // Apple red

    // Power-ups: distinct bright colors that pop against dark bg
    crimson.powerUpSpeed     = {0, 200, 255, 255};    // Electric cyan
    crimson.powerUpMultiplier = {255, 200, 0, 255};   // Gold
    crimson.powerUpShrink    = {200, 80, 255, 255};   // Bright purple

    // Obstacles: dark reddish-gray (dangerous but subtle)
    crimson.obstacle         = {120, 30, 40, 255};

    // UI text: white primary, muted secondary
    crimson.textPrimary      = {240, 235, 240, 255};
    crimson.textSecondary    = {140, 120, 135, 255};
    crimson.accent           = {220, 30, 60, 255};    // Crimson accent
    crimson.hudBackground    = {10, 4, 12, 220};

    // Vortex background: red/crimson/orange particle hues
    crimson.circleGlow1      = {220, 30, 50, 50};     // Red glow
    crimson.circleGlow2      = {180, 20, 60, 35};     // Dark rose
    crimson.circleGlow3      = {100, 10, 30, 20};     // Muted blood
    crimson.particleColor    = {220, 50, 80, 180};    // Red-rose particles

    // Vortex-specific: base hue for HSL particle coloring (0 = red, 120 = green...)
    crimson.vortexBaseHue    = 0;     // Red hue range
    crimson.vortexRangeHue   = 40;    // Spans red to orange

    themes.push_back(crimson);

    // =========================================================================
    // THEME 2: Neon Venom (dark + glowing neon green)
    // =========================================================================
    Theme neon;
    neon.name = "Neon Venom";

    neon.background      = {10, 10, 20, 255};
    neon.gridLine         = {30, 30, 50, 80};
    neon.gridBg           = {15, 15, 30, 200};

    neon.snakeHead        = {0, 255, 120, 255};
    neon.snakeBody         = {0, 200, 80, 255};

    neon.food             = {255, 50, 80, 255};

    neon.powerUpSpeed     = {0, 200, 255, 255};
    neon.powerUpMultiplier = {255, 215, 0, 255};
    neon.powerUpShrink    = {180, 100, 255, 255};

    neon.obstacle         = {150, 40, 50, 255};

    neon.textPrimary      = {240, 240, 250, 255};
    neon.textSecondary    = {150, 150, 170, 255};
    neon.accent           = {0, 255, 120, 255};
    neon.hudBackground    = {20, 20, 40, 220};

    neon.circleGlow1      = {255, 50, 80, 60};
    neon.circleGlow2      = {255, 100, 120, 40};
    neon.circleGlow3      = {100, 116, 139, 25};
    neon.particleColor    = {99, 102, 241, 180};

    neon.vortexBaseHue    = 120;    // Green hue
    neon.vortexRangeHue   = 80;     // Green to cyan range

    themes.push_back(neon);

    // =========================================================================
    // THEME 3: Classic Retro (old-school green-on-black)
    // =========================================================================
    Theme retro;
    retro.name = "Classic Retro";

    retro.background      = {0, 0, 0, 255};
    retro.gridLine         = {20, 40, 20, 80};
    retro.gridBg           = {5, 15, 5, 200};

    retro.snakeHead        = {0, 200, 0, 255};
    retro.snakeBody         = {0, 150, 0, 255};

    retro.food             = {255, 0, 0, 255};

    retro.powerUpSpeed     = {0, 150, 200, 255};
    retro.powerUpMultiplier = {200, 200, 0, 255};
    retro.powerUpShrink    = {150, 0, 200, 255};

    retro.obstacle         = {100, 100, 100, 255};

    retro.textPrimary      = {0, 220, 0, 255};
    retro.textSecondary    = {0, 120, 0, 255};
    retro.accent           = {0, 255, 0, 255};
    retro.hudBackground    = {0, 10, 0, 220};

    retro.circleGlow1      = {0, 150, 0, 30};
    retro.circleGlow2      = {0, 100, 0, 20};
    retro.circleGlow3      = {0, 60, 0, 15};
    retro.particleColor    = {0, 180, 0, 100};

    retro.vortexBaseHue    = 120;   // Green
    retro.vortexRangeHue   = 30;    // Narrow green range

    themes.push_back(retro);
}

// =============================================================================
// GetTheme — Returns the currently active theme
// =============================================================================
const Theme& ThemeManager::GetTheme() const {
    return themes[currentIndex];
}

// =============================================================================
// NextTheme — Cycle to the next theme (wraps around to first)
// =============================================================================
void ThemeManager::NextTheme() {
    currentIndex = (currentIndex + 1) % (int)themes.size();
}

std::string ThemeManager::GetThemeName() const {
    return themes[currentIndex].name;
}

int ThemeManager::GetThemeIndex() const {
    return currentIndex;
}
