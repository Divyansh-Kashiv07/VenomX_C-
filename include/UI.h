// =============================================================================
// UI.h — User Interface helper functions
// =============================================================================
// This module provides reusable functions for drawing UI elements like:
//   - Centered text, buttons, title text with glow
//   - HUD (heads-up display) showing score, difficulty, etc.
//   - Menu screens with selectable options
//   - Fade-in/out transitions between screens
//
// These are FREE FUNCTIONS (not in a class) because they don't need to
// store state — they just draw things based on the parameters you pass in.
//
// CONCEPT: Separation of concerns
//   The Game class handles LOGIC (what to do). The UI module handles
//   PRESENTATION (how to show it). This makes both easier to understand
//   and modify independently.
// =============================================================================

#pragma once

#include "raylib.h"
#include "GameState.h"
#include "ThemeManager.h"
#include "ScoreManager.h"
#include <string>
#include <vector>

// =============================================================================
// Text drawing helpers
// =============================================================================

// Draw text centered horizontally at the given Y position
void DrawCenteredText(const char* text, int y, int fontSize, Color color);

// Draw text centered both horizontally and vertically at a position
void DrawCenteredTextEx(const char* text, int x, int y, int fontSize, Color color);

// Draw the "VenomX" title with a glowing neon effect
void DrawGlowTitle(const char* text, int y, int fontSize, Color color, Color glowColor);

// =============================================================================
// Menu & button helpers
// =============================================================================

// Represents a single menu option with text and whether it's selected
struct MenuItem {
    std::string text;
    bool selected;
};

// Draw a vertical menu using modern 3D glassmorphic buttons
// Returns: the index of the currently selected item
void DrawModernMenu(const std::vector<MenuItem>& items, int startY, int screenW, int screenH,
                    const Theme& theme);

// Draw a single interactive 3D glassmorphic button (Rainbow Button style)
void DrawModernButton(const char* text, float x, float y, float width, float height,
                      bool selected, float time, const Theme& theme);

// =============================================================================
// HUD — Heads-Up Display
// =============================================================================

// Draw the modern floating game HUD at the top of the screen
// Shows: animated score, high score, difficulty
void DrawModernHUD(float displayedScore, int highScore, float popTimer,
                   Difficulty difficulty, int screenW, const Theme& theme);

// Draw the play area boundary (no more grid lines for modern look)
void DrawPlayArea(int screenW, int screenH, int cellSize, int gridOffsetX, int gridOffsetY, const Theme& theme);

// =============================================================================
// Screen transitions
// =============================================================================

// Draw a fade overlay (for transitions between screens)
// alpha: 0.0 = fully transparent, 1.0 = fully opaque black
void DrawFadeOverlay(float alpha, int screenW, int screenH);

// =============================================================================
// Specific screen drawing functions
// =============================================================================

// Draw the pause overlay on top of gameplay
void DrawPauseOverlay(int screenW, int screenH, const Theme& theme);

// Draw the game over screen with score and initials entry prompt
void DrawGameOverScreen(int score, bool isHighScore, const std::string& initials,
                        int screenW, int screenH, const Theme& theme);

// Draw the leaderboard screen
void DrawLeaderboardScreen(const std::vector<ScoreEntry>& entries,
                           int screenW, int screenH, const Theme& theme);

// Draw the difficulty selection screen
void DrawDifficultyScreen(Difficulty current, int screenW, int screenH, const Theme& theme);

// Draw the settings screen
void DrawSettingsScreen(const Theme& theme, const std::string& themeName,
                        bool obstaclesEnabled, bool musicEnabled, int screenW, int screenH);
