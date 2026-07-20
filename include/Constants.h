// =============================================================================
// Constants.h — All game configuration values in one place
// =============================================================================
// WHY this file exists:
//   Instead of scattering numbers like "800" and "20" throughout the code,
//   we define them here with descriptive names. This makes the code readable
//   and lets you tweak the game by changing values in ONE place.
//
// CONCEPT: Named constants vs magic numbers (exam topic!)
//   Magic number: if (x > 800)        — What is 800? Unclear!
//   Named constant: if (x > SCREEN_W) — Oh, the screen width! Clear!
// =============================================================================

#pragma once

// =============================================================================
// WINDOW SETTINGS
// =============================================================================
// Default fallback window size (used if monitor detection fails).
// At runtime, the game detects your monitor resolution and goes fullscreen.
constexpr int DEFAULT_SCREEN_WIDTH  = 1366;
constexpr int DEFAULT_SCREEN_HEIGHT = 768;

// Target frames per second for rendering (how smooth the game looks)
// Note: snake movement speed is controlled SEPARATELY — see TICK rates below
constexpr int TARGET_FPS = 60;

// =============================================================================
// GRID SETTINGS
// =============================================================================
// The game world is divided into a grid of cells. The snake moves one cell
// at a time. Think of it like graph paper — each cell is a square.
// These are BASE values — actual pixel sizes are calculated at runtime based
// on the screen resolution so the grid scales properly.
constexpr int CELL_COUNT = 30;     // 30 cells across and down

// =============================================================================
// SNAKE MOVEMENT SPEED — controlled by "ticks per second"
// =============================================================================
// The snake doesn't move every frame (that would be too fast at 60 FPS!).
// Instead, it moves on a TIMER. Lower interval = faster snake.
// We measure this in seconds between moves.
//
// Easy:   snake moves every 0.18 seconds  (~5.5 moves/sec) — relaxed pace
// Medium: snake moves every 0.12 seconds  (~8.3 moves/sec) — moderate challenge
// Hard:   snake moves every 0.07 seconds  (~14 moves/sec)  — intense!
constexpr float EASY_TICK_INTERVAL   = 0.18f;
constexpr float MEDIUM_TICK_INTERVAL = 0.12f;
constexpr float HARD_TICK_INTERVAL   = 0.07f;

// Speed boost power-up multiplier — makes the snake move 1.5x faster
constexpr float SPEED_BOOST_MULTIPLIER = 0.6f;  // Multiply tick interval by this

// =============================================================================
// SCORING
// =============================================================================
constexpr int FOOD_SCORE           = 10;    // Points per food eaten
constexpr int SCORE_MULTIPLIER_VAL = 2;     // 2x score when multiplier active
constexpr int MAX_LEADERBOARD      = 10;    // Top 10 high scores stored
constexpr int MAX_INITIALS_LENGTH  = 3;     // Player initials: "AAA", "BOB", etc.

// --- Animated score (Subway Surfers style) ---
constexpr float SCORE_LERP_SPEED   = 8.0f;  // How fast displayed score catches up
constexpr float SCORE_POP_DURATION = 0.25f;  // Duration of the "pop" scale effect
constexpr float SCORE_POP_SCALE    = 1.4f;   // Max scale during pop (1.0 = normal)

// =============================================================================
// POWER-UPS
// =============================================================================
// How often power-ups appear and how long they last (in seconds)
constexpr float POWERUP_SPAWN_INTERVAL = 12.0f;  // New power-up every 12 seconds
constexpr float POWERUP_DURATION       = 6.0f;   // Each power-up lasts 6 seconds
constexpr int   SHRINK_AMOUNT          = 3;       // Shrink power-up removes 3 segments

// =============================================================================
// OBSTACLES
// =============================================================================
// Number of obstacles placed on the grid per difficulty level
constexpr int EASY_OBSTACLES   = 5;
constexpr int MEDIUM_OBSTACLES = 10;
constexpr int HARD_OBSTACLES   = 18;

// =============================================================================
// VISUAL SETTINGS
// =============================================================================
// Sizes for drawing food and power-ups (as a fraction of cell size)
constexpr float FOOD_RADIUS_FRACTION    = 0.35f;  // Food circle radius
constexpr float POWERUP_RADIUS_FRACTION = 0.4f;   // Power-up circle radius

// Animation speeds (in seconds)
constexpr float MENU_FADE_SPEED     = 2.0f;   // Menu fade-in speed
constexpr float PULSE_SPEED         = 3.0f;   // Pulsing animation speed

// =============================================================================
// VORTEX BACKGROUND — Inspired by the React Vortex component
// =============================================================================
// The vortex uses noise-driven particles that flow in organic swirling patterns.
// Each particle is drawn as a short glowing line segment with HSL coloring.
constexpr int   VORTEX_PARTICLE_COUNT  = 400;    // Number of vortex particles
constexpr float VORTEX_BASE_SPEED      = 0.0f;   // Base movement speed
constexpr float VORTEX_RANGE_SPEED     = 1.5f;   // Random speed variation
constexpr float VORTEX_BASE_RADIUS     = 1.0f;   // Base line thickness
constexpr float VORTEX_RANGE_RADIUS    = 2.0f;   // Random thickness variation
constexpr int   VORTEX_BASE_TTL        = 50;      // Minimum particle lifetime (frames)
constexpr int   VORTEX_RANGE_TTL       = 150;     // Random lifetime variation (frames)
constexpr float VORTEX_NOISE_STEPS     = 3.0f;   // Noise complexity multiplier
constexpr float VORTEX_X_OFF           = 0.00125f; // Noise X offset scale
constexpr float VORTEX_Y_OFF           = 0.00125f; // Noise Y offset scale
constexpr float VORTEX_Z_OFF           = 0.0005f;  // Noise time evolution speed

// =============================================================================
// MODERN BUTTON CONSTANTS
// =============================================================================
constexpr float BUTTON_WIDTH           = 320.0f;  // Default button width
constexpr float BUTTON_HEIGHT          = 55.0f;   // Default button height
constexpr float BUTTON_ROUNDNESS       = 0.35f;   // Corner roundness (0-1)
constexpr float BUTTON_SPACING         = 18.0f;   // Space between buttons
constexpr float BUTTON_GLOW_SPEED      = 2.5f;    // Rainbow glow animation speed
constexpr float BUTTON_HOVER_SCALE     = 1.05f;   // Scale when selected

// =============================================================================
// FILE PATHS
// =============================================================================
// Where the leaderboard data is saved. This file is created automatically
// in the same folder as the .exe when the player gets a high score.
// Format: plain text, one entry per line: "AAA 12345"
constexpr const char* SCORES_FILE = "assets/scores.txt";

// Sound file paths — the student should place real .wav files here
// The game will still run if these files are missing (graceful fallback)
constexpr const char* SFX_EAT      = "assets/sounds/eat.wav";
constexpr const char* SFX_GAMEOVER = "assets/sounds/gameover.wav";
constexpr const char* SFX_POWERUP  = "assets/sounds/powerup.wav";
constexpr const char* MUSIC_BG     = "assets/sounds/music.mp3";
