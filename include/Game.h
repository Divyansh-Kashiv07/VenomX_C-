// =============================================================================
// Game.h — The master Game class (owns everything, runs the game loop)
// =============================================================================
// This is the "brain" of the game. It:
//   1. Creates and owns all game objects (snake, food, power-ups, etc.)
//   2. Runs the main game loop (while window is open: update → draw)
//   3. Manages the state machine (which screen is active)
//   4. Handles input and routes it to the appropriate handler
//
// CONCEPT: Game Loop (exam topic!)
//   Every game follows the same basic loop:
//     while (game is running) {
//         HandleInput();    // Read keyboard/mouse
//         Update();         // Move things, check collisions, apply rules
//         Draw();           // Render everything to the screen
//     }
//   raylib runs this at our target FPS (60). The snake moves on a slower
//   timer (the "tick" — see Constants.h) so it doesn't zoom across the screen.
//
// CONCEPT: State Machine (exam topic!)
//   The game can be in exactly ONE state at a time (see GameState enum).
//   Each state has its own Update and Draw logic. We use switch/case
//   to route to the right handler based on the current state.
// =============================================================================

#pragma once

#include "raylib.h"
#include "GameState.h"
#include "Snake.h"
#include "Food.h"
#include "PowerUp.h"
#include "Obstacle.h"
#include "ScoreManager.h"
#include "ThemeManager.h"
#include "AudioManager.h"
#include "Background.h"
#include "LoadingScreen.h"

class Game {
public:
    // -------------------------------------------------------------------------
    // Constructor — Set up all game objects and initial state
    // -------------------------------------------------------------------------
    Game();

    // -------------------------------------------------------------------------
    // Destructor — Clean up resources
    // -------------------------------------------------------------------------
    ~Game();

    // -------------------------------------------------------------------------
    // Run — The main game loop (call this from main.cpp and it loops forever)
    // -------------------------------------------------------------------------
    // This function doesn't return until the player closes the window.
    void Run();

private:
    // ============================
    // Game objects (composition)
    // ============================
    Snake         snake;           // The player's snake
    Food          food;            // Food item on the grid
    PowerUp       powerUp;         // Power-up system
    ObstacleManager obstacles;     // Static obstacles
    ScoreManager  scoreManager;    // Score tracking & leaderboard
    ThemeManager  themeManager;    // Visual themes
    AudioManager  audioManager;    // Sound effects & music
    Background    background;      // Animated background effects
    LoadingScreen loadingScreen;   // Loading screen system

    // ============================
    // State machine
    // ============================
    GameState  currentState;       // Which screen is active right now
    Difficulty currentDifficulty;  // Current difficulty setting

    // ============================
    // Timing
    // ============================
    float moveTimer;               // Counts up — when it hits tickInterval, snake moves
    float tickInterval;            // Seconds between snake moves (from difficulty)

    // ============================
    // Transition / animation
    // ============================
    float fadeAlpha;               // Current fade overlay opacity (0.0 - 1.0)
    float titleTimer;              // Timer for title screen animations
    float loadingTimer;            // Timer for the loading screen transition

    // ============================
    // Game Over / Initials entry
    // ============================
    std::string playerInitials;    // Player's initials being entered (up to 3 chars)
    bool newHighScore;             // Did the player make it into the top 10?

    // ============================
    // Menu navigation
    // ============================
    int menuSelection;             // Currently highlighted menu option
    int difficultySelection;       // Currently highlighted difficulty option
    int settingsSelection;         // Currently highlighted settings option

    // ============================
    // Game state flags & Modern UI
    // ============================
    float gameTime;                // Total time played in current game (for HUD)
    float displayedScore;          // Animated score (Subway Surfers style)
    float scorePopTimer;           // Timer for the score "pop" animation
    
    int screenW;                   // Current screen width
    int screenH;                   // Current screen height
    int cellSize;                  // Dynamic grid cell size
    int gridOffsetX;               // Dynamic grid X offset
    int gridOffsetY;               // Dynamic grid Y offset
    bool isFullscreen;             // Is the game currently in fullscreen?

    // =========================================================================
    // State handlers — each state has its own Update and Draw function
    // =========================================================================

    // --- Title screen ---
    void UpdateTitle();
    void DrawTitle();

    // --- Main menu ---
    void UpdateMenu();
    void DrawMenu();

    // --- Difficulty selection ---
    void UpdateDifficultySelect();
    void DrawDifficultySelect();

    // --- Settings ---
    void UpdateSettings();
    void DrawSettings();

    // --- Loading ---
    void UpdateLoading();
    void DrawLoading();

    // --- Gameplay ---
    void UpdateGameplay();
    void DrawGameplay();

    // --- Paused ---
    void UpdatePaused();
    void DrawPaused();

    // --- Game Over ---
    void UpdateGameOver();
    void DrawGameOver();

    // --- Leaderboard ---
    void UpdateLeaderboard();
    void DrawLeaderboard();

    // =========================================================================
    // Helper functions
    // =========================================================================

    // Start a new game — reset snake, food, score, etc.
    void StartNewGame();

    // Get the tick interval for the current difficulty (and power-up effects)
    float GetCurrentTickInterval() const;

    // Handle gameplay input (movement keys)
    void HandleMovementInput();

    // Check all collisions (wall, self, obstacle, food, power-up)
    void CheckCollisions();

    // Transition to a new state (with optional fade)
    void ChangeState(GameState newState);
};
