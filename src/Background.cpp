// =============================================================================
// Background.cpp — Silk Background Implementation
// =============================================================================

#include "Background.h"
#include <cmath>

Background::Background() : time(0.0f) {
}

void Background::Reinit(int screenW, int screenH) {
    // No state needed for math-based rendering
}

void Background::Update(float dt, int screenW, int screenH) {
    // Speed = 5 as requested by user, mapped to reasonable float movement
    time += dt * 5.0f; 
}

// HSL to RGB helper
static Color HSLtoColor(float h, float s, float l, float a) {
    float c = (1.0f - fabsf(2.0f * l - 1.0f)) * s;
    float x = c * (1.0f - fabsf(fmodf(h / 60.0f, 2.0f) - 1.0f));
    float m = l - c / 2.0f;

    float r = 0, g = 0, b = 0;
    if      (h < 60)  { r = c; g = x; b = 0; }
    else if (h < 120) { r = x; g = c; b = 0; }
    else if (h < 180) { r = 0; g = c; b = x; }
    else if (h < 240) { r = 0; g = x; b = c; }
    else if (h < 300) { r = x; g = 0; b = c; }
    else              { r = c; g = 0; b = x; }

    return {
        (unsigned char)((r + m) * 255),
        (unsigned char)((g + m) * 255),
        (unsigned char)((b + m) * 255),
        (unsigned char)(a * 255)
    };
}

void Background::DrawSilk(int screenW, int screenH, int baseHue, int rangeHue, float alphaMultiplier) const {
    int numRibbons = 12;
    float noiseIntensity = 1.5f;
    
    BeginBlendMode(BLEND_ADDITIVE);
    
    for (int i = 0; i < numRibbons; i++) {
        // Distribute ribbons vertically
        float baseY = (screenH / (float)(numRibbons + 1)) * (i + 1);
        
        // Ribbon unique offset and speed variation
        float offset = i * 2.14f;
        
        // Color for this ribbon
        float hue = baseHue + sinf(i * 0.5f) * rangeHue;
        if (hue < 0) hue += 360;
        if (hue > 360) hue -= 360;
        
        Color ribCol = HSLtoColor(hue, 0.8f, 0.5f, 0.05f * alphaMultiplier);
        
        int steps = 40; // number of segments across the screen
        float stepX = (float)screenW / steps;
        
        for (int j = 0; j < steps; j++) {
            float x1 = j * stepX;
            float x2 = (j + 1) * stepX;
            
            // X mapped to a smaller range for frequency
            float nx1 = x1 / screenW * noiseIntensity * 3.0f;
            float nx2 = x2 / screenW * noiseIntensity * 3.0f;
            
            // Stacked sine waves for smooth noise
            float y1 = baseY 
                     + sinf(nx1 + time * 0.1f + offset) * (screenH * 0.25f)
                     + sinf(nx1 * 2.3f - time * 0.15f + offset) * (screenH * 0.1f);
                     
            float y2 = baseY 
                     + sinf(nx2 + time * 0.1f + offset) * (screenH * 0.25f)
                     + sinf(nx2 * 2.3f - time * 0.15f + offset) * (screenH * 0.1f);
            
            // Draw a thick ribbon segment via multiple lines
            for (float thick = -24; thick <= 24; thick += 3.0f) {
                // Fade out towards the edges of the ribbon
                float fade = 1.0f - (fabsf(thick) / 24.0f);
                Color fadeCol = {ribCol.r, ribCol.g, ribCol.b, (unsigned char)(ribCol.a * fade)};
                DrawLineEx({x1, y1 + thick}, {x2, y2 + thick}, 3.0f, fadeCol);
            }
        }
    }
    
    EndBlendMode();
}

void Background::Draw(int screenW, int screenH, int baseHue, int rangeHue) const {
    DrawSilk(screenW, screenH, baseHue, rangeHue, 1.0f);
}

void Background::DrawMenuBackground(int screenW, int screenH, int baseHue, int rangeHue) const {
    DrawSilk(screenW, screenH, baseHue, rangeHue, 0.5f);
}
