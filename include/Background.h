// =============================================================================
// Background.h — Silk Background System
// =============================================================================

#pragma once

#include "raylib.h"

class Background {
public:
    Background();
    
    // Initialize or re-initialize based on screen size
    void Reinit(int screenW, int screenH);
    
    // Update animation state
    void Update(float dt, int screenW, int screenH);
    
    // Draw the silk ribbons (for gameplay)
    void Draw(int screenW, int screenH, int baseHue, int rangeHue) const;
    
    // Draw the silk ribbons (for menus, optionally dimmer)
    void DrawMenuBackground(int screenW, int screenH, int baseHue, int rangeHue) const;

private:
    float time;
    
    // Helper to draw the actual silk waves
    void DrawSilk(int screenW, int screenH, int baseHue, int rangeHue, float alphaMultiplier) const;
};
