// =============================================================================
// GameState.h — Enums for game states and difficulty levels
// =============================================================================
// WHY this file exists:
//   A game has multiple "screens" — title, menu, gameplay, game over, etc.
//   Instead of using messy boolean flags (isPlaying, isMenuOpen, isPaused...),
//   we use an ENUM to represent the current state. The game loop checks this
//   enum and runs the appropriate update/draw code for that state.
//
// CONCEPT: State Machine (exam topic!)
//   A state machine is a design pattern where an object (the game) can be in
//   exactly ONE state at a time. Transitions happen based on user input or
//   game events. Example: GAMEPLAY --[press ESC]--> PAUSED --[press ESC]--> GAMEPLAY
//
// CONCEPT: enum class (C++11 feature)
//   'enum class' is safer than plain 'enum' because it prevents accidental
//   comparisons between unrelated enums. You MUST write GameState::GAMEPLAY,
//   not just GAMEPLAY — this avoids name collisions.
// =============================================================================

#pragma once

// -----------------------------------------------------------------------------
// GameState — Which screen/mode is currently active
// -----------------------------------------------------------------------------
// The Game class uses a switch(currentState) to decide what to update and draw.
// Only ONE state is active at any time.
enum class GameState {
    TITLE,              // Animated title screen with "VenomX" logo
    MENU,               // Main menu: Play, Settings, Leaderboard, Quit
    DIFFICULTY_SELECT,  // Choose Easy / Medium / Hard
    SETTINGS,           // Theme selection, music toggle, obstacle toggle
    LOADING,            // Loading screen transition
    GAMEPLAY,           // The actual snake game is running
    PAUSED,             // Game is paused (overlay on top of gameplay)
    GAME_OVER,          // Game ended — show score, enter initials
    LEADERBOARD         // Display top 10 high scores
};

// -----------------------------------------------------------------------------
// Difficulty — Controls snake speed and obstacle count
// -----------------------------------------------------------------------------
enum class Difficulty {
    EASY,     // Slow snake, few obstacles    — for beginners
    MEDIUM,   // Moderate speed, some obstacles — balanced challenge
    HARD      // Fast snake, many obstacles   — for experts
};

// -----------------------------------------------------------------------------
// PowerUpType — Different power-up effects the player can collect
// -----------------------------------------------------------------------------
// Each type changes the game in a unique way for a limited time.
enum class PowerUpType {
    SPEED_BOOST,       // Snake moves faster temporarily (risky but exciting!)
    SCORE_MULTIPLIER,  // All food gives 2x points
    SHRINK             // Snake body gets shorter (easier to navigate)
};
