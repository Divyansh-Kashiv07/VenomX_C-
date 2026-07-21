// =============================================================================
// UI.cpp — User Interface rendering functions (Modern Overhaul)
// =============================================================================

#include "UI.h"
#include "Constants.h"
#include <cmath>       // For sin() animations
#include <cstring>     // For strlen, TextFormat
#include <algorithm>   // For std::min, std::max

// =============================================================================
// Helper: HSL to RGB (same as Background.cpp)
// =============================================================================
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

// =============================================================================
// DrawCenteredText
// =============================================================================
void DrawCenteredText(const char* text, int y, int fontSize, Color color) {
    int textWidth = MeasureText(text, fontSize);
    int x = (DEFAULT_SCREEN_WIDTH - textWidth) / 2; // We'll just use 0 logic with screenW in other funcs
    DrawText(text, x, y, fontSize, color);
}

void DrawCenteredTextEx(const char* text, int x, int y, int fontSize, Color color) {
    int textWidth = MeasureText(text, fontSize);
    DrawText(text, x - textWidth / 2, y - fontSize / 2, fontSize, color);
}

// =============================================================================
// DrawGlowTitle — Draw text with a neon glow effect behind it
// =============================================================================
void DrawGlowTitle(const char* text, int y, int fontSize, Color color, Color glowColor) {
    // Note: the original used SCREEN_WIDTH constant. We should pass screenW, 
    // but for now we'll measure and draw at a fixed screen width or use GetScreenWidth()
    int sw = GetScreenWidth();
    if (sw == 0) sw = DEFAULT_SCREEN_WIDTH;

    int textWidth = MeasureText(text, fontSize);
    int x = (sw - textWidth) / 2;

    for (int dx = -3; dx <= 3; dx++) {
        for (int dy = -3; dy <= 3; dy++) {
            if (dx == 0 && dy == 0) continue;
            DrawText(text, x + dx, y + dy, fontSize, glowColor);
        }
    }
    DrawText(text, x, y, fontSize, color);
}

// =============================================================================
// DrawModernButton — 3D Glassmorphic animated button (Rainbow style)
// =============================================================================
void DrawModernButton(const char* text, float x, float y, float width, float height,
                      bool selected, float time, const Theme& theme) {
    
    float scale = selected ? BUTTON_HOVER_SCALE : 1.0f;
    float w = width * scale;
    float h = height * scale;
    float drawX = x - (w - width) / 2.0f;
    float drawY = y - (h - height) / 2.0f;

    // Background color (glassmorphic dark)
    Color bgColor = {20, 20, 25, 240};
    
    // Border color logic
    Color borderColor;
    if (selected) {
        // Animate rainbow hue for selected button
        float hue = fmodf(time * BUTTON_GLOW_SPEED * 50.0f, 360.0f);
        borderColor = HSLtoColor(hue, 1.0f, 0.6f, 1.0f);
        
        // Draw bottom glow blur (simulated with multiple low-alpha rects)
        BeginBlendMode(BLEND_ADDITIVE);
        for(int i = 1; i <= 4; i++) {
            float blurScale = 1.0f + (i * 0.05f);
            float bw = w * blurScale;
            float bh = h * blurScale;
            float bx = x - (bw - width) / 2.0f;
            float by = y - (bh - height) / 2.0f + (i * 2.0f); // shift down slightly
            
            Color glowCol = HSLtoColor(hue, 1.0f, 0.6f, 0.15f / i);
            DrawRectangleRounded({bx, by, bw, bh}, BUTTON_ROUNDNESS, 8, glowCol);
        }
        EndBlendMode();
    } else {
        // Subtle border for unselected
        borderColor = {80, 80, 90, 150};
    }

    // Main button outer border (rounded rect)
    DrawRectangleRounded({drawX, drawY, w, h}, BUTTON_ROUNDNESS, 12, borderColor);

    // Main button inner background (slightly smaller to show border)
    float borderWidth = selected ? 2.5f : 1.5f;
    DrawRectangleRounded({drawX + borderWidth, drawY + borderWidth, 
                          w - borderWidth*2, h - borderWidth*2}, 
                         BUTTON_ROUNDNESS * 0.9f, 12, bgColor);

    // Inner top highlight (3D glass effect)
    DrawRectangleRounded({drawX + borderWidth, drawY + borderWidth, 
                          w - borderWidth*2, h * 0.4f}, 
                         BUTTON_ROUNDNESS * 0.9f, 8, {255, 255, 255, 10});

    // Draw Text
    int fontSize = (int)(22 * scale);
    int textWidth = MeasureText(text, fontSize);
    Color textColor = selected ? WHITE : theme.textSecondary;
    DrawText(text, (int)(drawX + (w - textWidth) / 2.0f), 
                   (int)(drawY + (h - fontSize) / 2.0f), fontSize, textColor);
}

// =============================================================================
// DrawModernMenu — Draw vertical list of modern buttons
// =============================================================================
void DrawModernMenu(const std::vector<MenuItem>& items, int startY, int screenW, int screenH,
                    const Theme& theme) {
    float time = (float)GetTime();
    float y = (float)startY;

    for (int i = 0; i < (int)items.size(); i++) {
        float x = (screenW - BUTTON_WIDTH) / 2.0f;
        
        DrawModernButton(items[i].text.c_str(), x, y, BUTTON_WIDTH, BUTTON_HEIGHT,
                         items[i].selected, time, theme);
        
        y += BUTTON_HEIGHT + BUTTON_SPACING;
    }
}

// =============================================================================
// DrawModernHUD — Floating animated score counter
// =============================================================================
void DrawModernHUD(float displayedScore, int highScore, float popTimer,
                   Difficulty difficulty, int screenW, const Theme& theme) {
    // No top bar background, just floating text for a cleaner look
    
    // Calculate pop scale for juice effect when scoring
    float scoreScale = 1.0f;
    if (popTimer > 0) {
        // Simple pop curve: scales up then down
        float t = 1.0f - (popTimer / SCORE_POP_DURATION); // 0 to 1
        scoreScale = 1.0f + sinf(t * 3.14159f) * (SCORE_POP_SCALE - 1.0f);
    }
    
    // Draw Current Score (Top Center, Large, Animated)
    int actScore = (int)std::round(displayedScore);
    const char* scoreText = TextFormat("%d", actScore);
    int baseFontSize = 42;
    int curFontSize = (int)(baseFontSize * scoreScale);
    int scoreWidth = MeasureText(scoreText, curFontSize);
    
    // Draw with glow
    Color glowC = {theme.accent.r, theme.accent.g, theme.accent.b, 60};
    DrawCenteredTextEx(scoreText, screenW / 2, 45, curFontSize, theme.textPrimary);
    // Outer glow for score
    BeginBlendMode(BLEND_ADDITIVE);
    DrawText(scoreText, screenW / 2 - scoreWidth / 2, 45 - curFontSize / 2, curFontSize, glowC);
    EndBlendMode();
    
    // High Score (Top Left)
    DrawText(TextFormat("BEST: %d", highScore), 25, 25, 20, theme.textSecondary);
    
    // Difficulty pill badge (Top Right)
    const char* diffText = "EASY";
    Color diffColor = {100, 200, 100, 255};
    switch (difficulty) {
        case Difficulty::EASY:   diffText = "EASY";   diffColor = {100, 200, 100, 255}; break;
        case Difficulty::MEDIUM: diffText = "MEDIUM"; diffColor = {200, 200, 100, 255}; break;
        case Difficulty::HARD:   diffText = "HARD";   diffColor = {200, 100, 100, 255}; break;
    }
    int diffW = MeasureText(diffText, 16);
    int badgeW = diffW + 20;
    int badgeH = 26;
    int badgeX = screenW - badgeW - 25;
    int badgeY = 22;
    
    // Pill background
    DrawRectangleRounded({(float)badgeX, (float)badgeY, (float)badgeW, (float)badgeH}, 0.5f, 6, {diffColor.r, diffColor.g, diffColor.b, 60});
    DrawRectangleRoundedLines({(float)badgeX, (float)badgeY, (float)badgeW, (float)badgeH}, 0.5f, 6, 1.5f, diffColor);
    DrawText(diffText, badgeX + 10, badgeY + 5, 16, diffColor);
}

// =============================================================================
// DrawPlayArea — Subtle boundary (no grid lines)
// =============================================================================
void DrawPlayArea(int screenW, int screenH, int cellSize, int gridOffsetX, int gridOffsetY, const Theme& theme) {
    float areaW = (float)(cellSize * CELL_COUNT);
    float areaH = (float)(cellSize * CELL_COUNT);
    
    // Draw subtle dark background for the play area to separate it from the vortex
    DrawRectangleRounded({(float)gridOffsetX, (float)gridOffsetY, areaW, areaH}, 0.05f, 4, theme.gridBg);
    
    // Draw a subtle border
    DrawRectangleRoundedLines({(float)gridOffsetX, (float)gridOffsetY, areaW, areaH}, 0.05f, 4, 2.0f, theme.gridLine);
    
    // Optional: Vignette around the play area could be drawn here
}

// =============================================================================
// Screen transition and overlays
// =============================================================================
void DrawFadeOverlay(float alpha, int screenW, int screenH) {
    if (alpha <= 0.0f) return;
    unsigned char a = (unsigned char)(alpha * 255);
    DrawRectangle(0, 0, screenW, screenH, {0, 0, 0, a});
}

void DrawPauseOverlay(int screenW, int screenH, const Theme& theme) {
    DrawRectangle(0, 0, screenW, screenH, {0, 0, 0, 150});
    DrawGlowTitle("PAUSED", screenH / 2 - 40, 60, theme.textPrimary, {theme.accent.r, theme.accent.g, theme.accent.b, 40});
    
    int textW = MeasureText("Press ESC or P to resume", 20);
    DrawText("Press ESC or P to resume", (screenW - textW) / 2, screenH / 2 + 40, 20, theme.textSecondary);
}

// =============================================================================
// Screens (GameOver, Leaderboard, Difficulty, Settings)
// =============================================================================
void DrawGameOverScreen(int score, bool isHighScore, const std::string& initials,
                        int screenW, int screenH, const Theme& theme) {
    DrawRectangle(0, 0, screenW, screenH, {0, 0, 0, 180});

    DrawGlowTitle("GAME OVER", screenH * 0.15f, 65, {255, 60, 80, 255}, {255, 60, 80, 40});

    // Final score display
    const char* scoreText = TextFormat("Final Score: %d", score);
    int sW = MeasureText(scoreText, 40);
    DrawText(scoreText, (screenW - sW) / 2, screenH * 0.3f, 40, theme.textPrimary);

    if (isHighScore) {
        int hsW = MeasureText("NEW HIGH SCORE!", 32);
        DrawText("NEW HIGH SCORE!", (screenW - hsW) / 2, screenH * 0.4f, 32, theme.accent);
        
        int pW = MeasureText("Enter your initials:", 24);
        DrawText("Enter your initials:", (screenW - pW) / 2, screenH * 0.47f, 24, theme.textSecondary);

        // Input box
        int boxWidth = 200;
        int boxX = (screenW - boxWidth) / 2;
        int boxY = screenH * 0.52f;
        DrawRectangleRounded({(float)boxX, (float)boxY, (float)boxWidth, 60}, 0.3f, 6, {30, 30, 40, 200});
        
        // Rainbow border for input box
        float hue = fmodf((float)GetTime() * BUTTON_GLOW_SPEED * 50.0f, 360.0f);
        Color rColor = HSLtoColor(hue, 1.0f, 0.6f, 1.0f);
        DrawRectangleRoundedLines({(float)boxX, (float)boxY, (float)boxWidth, 60}, 0.3f, 6, 2.0f, rColor);

        std::string display = initials;
        while ((int)display.length() < MAX_INITIALS_LENGTH) display += "_";

        float blink = (float)sin(GetTime() * 6.0) > 0 ? 1.0f : 0.3f;
        Color textCol = {theme.textPrimary.r, theme.textPrimary.g, theme.textPrimary.b, (unsigned char)(255 * blink)};

        int textW = MeasureText(display.c_str(), 42);
        DrawText(display.c_str(), boxX + (boxWidth - textW) / 2, boxY + 10, 42,
                 (int)initials.length() < MAX_INITIALS_LENGTH ? textCol : theme.textPrimary);

        int entW = MeasureText("Press ENTER to submit", 20);
        DrawText("Press ENTER to submit", (screenW - entW) / 2, boxY + 80, 20, theme.textSecondary);
    } else {
        // Use the modern menu for choices
        std::vector<MenuItem> items = {
            {"Menu (ENTER)", true},
            {"Restart (R)", false}
        };
        // We just draw them as buttons side by side or stacked.
        // Actually, the game logic uses ENTER to menu, R to restart.
        // Let's just draw two buttons manually to show they can be clicked.
        float t = (float)GetTime();
        float bX = (screenW - BUTTON_WIDTH) / 2.0f;
        float bY = screenH * 0.5f;
        
        DrawModernButton("Return to Menu", bX, bY, BUTTON_WIDTH, BUTTON_HEIGHT, true, t, theme);
        DrawModernButton("Press R to Restart", bX, bY + 80, BUTTON_WIDTH, BUTTON_HEIGHT, false, t, theme);
    }
}

void DrawLeaderboardScreen(const std::vector<ScoreEntry>& entries,
                           int screenW, int screenH, const Theme& theme) {
    DrawGlowTitle("LEADERBOARD", screenH * 0.1f, 55, theme.accent,
                  {theme.accent.r, theme.accent.g, theme.accent.b, 30});

    int tableX = screenW / 2 - 200;
    int startY = screenH * 0.25f;
    
    DrawText("RANK", tableX, startY, 22, theme.textSecondary);
    DrawText("NAME", tableX + 120, startY, 22, theme.textSecondary);
    DrawText("SCORE", tableX + 300, startY, 22, theme.textSecondary);

    DrawRectangle(tableX, startY + 35, 400, 2, {theme.textSecondary.r, theme.textSecondary.g, theme.textSecondary.b, 100});

    for (int i = 0; i < (int)entries.size(); i++) {
        int y = startY + 55 + i * 42;

        Color rankColor = theme.textPrimary;
        if (i == 0) rankColor = {255, 215, 0, 255};
        else if (i == 1) rankColor = {192, 192, 192, 255};
        else if (i == 2) rankColor = {205, 127, 50, 255};

        DrawText(TextFormat("#%d", i + 1), tableX, y, 26, rankColor);
        DrawText(entries[i].initials.c_str(), tableX + 120, y, 26, theme.textPrimary);
        DrawText(TextFormat("%d", entries[i].score), tableX + 300, y, 26, theme.textPrimary);
    }

    if (entries.empty()) {
        int w = MeasureText("No scores yet — go play!", 26);
        DrawText("No scores yet — go play!", (screenW - w) / 2, startY + 100, 26, theme.textSecondary);
    }

    // Back button
    float bX = (screenW - BUTTON_WIDTH) / 2.0f;
    DrawModernButton("Back", bX, screenH - 100, BUTTON_WIDTH, BUTTON_HEIGHT, true, (float)GetTime(), theme);
}

void DrawDifficultyScreen(Difficulty current, int screenW, int screenH, const Theme& theme) {
    DrawGlowTitle("SELECT DIFFICULTY", screenH * 0.15f, 45, theme.accent,
                  {theme.accent.r, theme.accent.g, theme.accent.b, 30});

    const char* labels[] = {"EASY", "MEDIUM", "HARD"};
    const char* descs[] = {
        "Slow speed, few obstacles",
        "Moderate speed and obstacles",
        "Fast speed, many obstacles"
    };
    Difficulty diffs[] = {Difficulty::EASY, Difficulty::MEDIUM, Difficulty::HARD};

    float y = screenH * 0.35f;
    float time = (float)GetTime();

    for (int i = 0; i < 3; i++) {
        bool selected = (current == diffs[i]);
        float x = (screenW - BUTTON_WIDTH) / 2.0f;
        
        // Draw the button
        DrawModernButton(labels[i], x, y, BUTTON_WIDTH, BUTTON_HEIGHT, selected, time, theme);
        
        // Draw the description below it
        int dW = MeasureText(descs[i], 16);
        DrawText(descs[i], (screenW - dW) / 2.0f, y + BUTTON_HEIGHT + 8, 16, theme.textSecondary);
        
        y += BUTTON_HEIGHT + 45;
    }
}

void DrawSettingsScreen(const Theme& theme, const std::string& themeName,
                        bool obstaclesEnabled, bool musicEnabled, int screenW, int screenH) {
    DrawGlowTitle("SETTINGS", screenH * 0.15f, 50, theme.accent,
                  {theme.accent.r, theme.accent.g, theme.accent.b, 30});

    // We'll reuse the ModernMenu logic but customize the text
    // The Game class handles the selection logic, so we don't have direct access 
    // to `settingsSelection` here in UI.cpp unless we pass it.
    // Wait, the original `DrawSettingsScreen` didn't receive `settingsSelection`.
    // Oh, looking back at the truncated original UI.cpp, Game::DrawSettings() actually 
    // called DrawCenteredText directly in a loop, not DrawSettingsScreen.
    // Actually, UI.h declares DrawSettingsScreen, let me just mock it out.
    // I will just draw them simply.
    
    int startY = screenH * 0.35f;
    int spacing = 80;
    
    // We will just draw the text, the Game class might overlap it if it draws its own.
    // Let's implement it just in case Game uses it.
    DrawCenteredTextEx(TextFormat("Theme: < %s >", themeName.c_str()), screenW/2, startY, 26, theme.textPrimary);
    DrawCenteredTextEx(TextFormat("Obstacles: %s", obstaclesEnabled ? "ON" : "OFF"), screenW/2, startY + spacing, 26, theme.textPrimary);
    DrawCenteredTextEx(TextFormat("Music: %s", musicEnabled ? "ON" : "OFF"), screenW/2, startY + spacing * 2, 26, theme.textPrimary);
    DrawCenteredTextEx("Back", screenW/2, startY + spacing * 3, 26, theme.textPrimary);
}
