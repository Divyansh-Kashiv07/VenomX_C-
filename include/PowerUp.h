// =============================================================================
// PowerUp.h — Power-up items with timed effects
// =============================================================================
// Power-ups spawn periodically on the grid and despawn after a timer expires.
// When the snake eats a power-up, it gains a temporary ability.
//
// Three types:
//   SPEED_BOOST      — Snake moves faster (risky but exciting!)
//   SCORE_MULTIPLIER — All food gives 2x points
//   SHRINK           — Snake body gets shorter (easier to navigate)
//
// CONCEPT: Timers in game development
//   We track time using float variables that count up each frame using
//   GetFrameTime() from raylib. When a timer exceeds its threshold, we
//   trigger an event (spawn, despawn, deactivate, etc.).
// =============================================================================

#pragma once

#include "raylib.h"
#include "GameState.h"    // For PowerUpType enum
#include <vector>
#include <deque>

class PowerUp {
public:
    // -------------------------------------------------------------------------
    // Constructor — Initializes power-up system (nothing spawned yet)
    // -------------------------------------------------------------------------
    PowerUp();

    // -------------------------------------------------------------------------
    // Update — Manage spawn timing and active duration
    // -------------------------------------------------------------------------
    // Called every frame. This handles:
    //   1. Counting up the spawn timer — when it hits the threshold, spawn one
    //   2. If a power-up is on the grid, count its lifespan — despawn if expired
    //   3. If a power-up effect is active on the player, count its duration
    void Update(float deltaTime,
                const std::deque<Vector2>& snakeBody,
                const std::vector<Vector2>& obstacles,
                Vector2 foodPos);

    // -------------------------------------------------------------------------
    // Draw — Render the power-up on the grid if one is currently spawned
    // -------------------------------------------------------------------------
    // Different power-up types are drawn with different colors so the player
    // can tell them apart. A shrinking timer bar shows remaining pickup time.
    void Draw(int cellSize, int gridOffsetX, int gridOffsetY) const;

    // -------------------------------------------------------------------------
    // DrawEffectHUD — Draw the active effect indicator on the HUD
    // -------------------------------------------------------------------------
    // Shows which power-up effect is currently active and how much time remains
    void DrawEffectHUD(int x, int y, int screenW) const;

    // -------------------------------------------------------------------------
    // CheckCollision — Check if the snake head is on the power-up
    // -------------------------------------------------------------------------
    // Returns true if the snake ate the power-up (head is on same cell).
    // Also activates the effect and removes the power-up from the grid.
    bool CheckCollision(Vector2 snakeHead);

    // -------------------------------------------------------------------------
    // Getters for active effects
    // -------------------------------------------------------------------------
    bool IsSpeedBoostActive() const;        // Is speed boost currently active?
    bool IsScoreMultiplierActive() const;   // Is 2x score currently active?
    bool IsEffectActive() const;            // Is ANY effect currently active?
    PowerUpType GetActiveType() const;      // Which effect is active?

    // -------------------------------------------------------------------------
    // Reset — Clear everything (called on new game)
    // -------------------------------------------------------------------------
    void Reset();

private:
    // --- Power-up on the grid (waiting to be picked up) ---
    bool isSpawned;          // Is there currently a power-up on the grid?
    Vector2 position;         // Grid position of the spawned power-up
    PowerUpType type;         // Type of the spawned power-up
    float spawnTimer;         // Time since last spawn (counts up to interval)
    float lifetimeTimer;      // How long the power-up has been on the grid

    // --- Active effect (after the player picks it up) ---
    bool effectActive;        // Is an effect currently applied to the player?
    PowerUpType activeType;   // Which effect is active
    float effectTimer;        // Time remaining for the active effect

    // -------------------------------------------------------------------------
    // SpawnAt — Place a power-up at a random valid position
    // -------------------------------------------------------------------------
    void SpawnAt(const std::deque<Vector2>& snakeBody,
                 const std::vector<Vector2>& obstacles,
                 Vector2 foodPos);

    // -------------------------------------------------------------------------
    // GetColor — Returns the display color for a given power-up type
    // -------------------------------------------------------------------------
    Color GetColor(PowerUpType t) const;
};
