// =============================================================================
// Snake.h — The Snake class (the player's character)
// =============================================================================
// The snake is a list of grid positions (cells). The head is at the front,
// and the tail is at the back. Each game tick, the head moves forward one cell
// in the current direction, and the tail is removed (unless the snake just ate
// food, in which case the tail stays — making the snake grow by 1 cell).
//
// VISUAL UPGRADE:
//   The Draw method now renders the snake with modern aesthetics:
//   - Smooth gradient from vivid head color to dark tail
//   - Glow aura around the head
//   - Eyes that follow the movement direction
//   - Glossy highlights on each segment
//
// CONCEPT: std::deque (double-ended queue)
//   We use a deque instead of a vector because we need to efficiently add
//   to the front (new head position) and remove from the back (old tail).
//   Deque supports push_front() and pop_back() in O(1) time — perfect!
//
// CONCEPT: struct Vector2 (from raylib)
//   raylib's Vector2 has two floats: x and y. We use it to store grid
//   positions (like {5, 3} meaning column 5, row 3 on the grid).
// =============================================================================

#pragma once

#include "raylib.h"
#include <deque>     // For the snake body — efficient front/back operations
#include <vector>    // For returning occupied positions

// The Snake class manages the player's snake — its body, movement, and collisions
class Snake {
public:
    // -------------------------------------------------------------------------
    // Constructor — Sets up the snake at a starting position
    // -------------------------------------------------------------------------
    Snake();

    // -------------------------------------------------------------------------
    // Reset — Put the snake back to its starting state (called on new game)
    // -------------------------------------------------------------------------
    void Reset();

    // -------------------------------------------------------------------------
    // Update — Move the snake one cell in its current direction
    // -------------------------------------------------------------------------
    void Update();

    // -------------------------------------------------------------------------
    // Draw — Render the snake with modern premium visuals
    // -------------------------------------------------------------------------
    // cellSize, gridOffsetX, gridOffsetY are computed at runtime based on
    // the screen resolution (for fullscreen support).
    void Draw(Color headColor, Color bodyColor,
              int cellSize, int gridOffsetX, int gridOffsetY) const;

    // -------------------------------------------------------------------------
    // SetDirection — Change the snake's movement direction
    // -------------------------------------------------------------------------
    void SetDirection(Vector2 newDirection);

    // -------------------------------------------------------------------------
    // Grow — Tell the snake to grow on the next tick
    // -------------------------------------------------------------------------
    void Grow();

    // -------------------------------------------------------------------------
    // Shrink — Remove segments from the tail (power-up effect)
    // -------------------------------------------------------------------------
    void Shrink(int amount);

    // -------------------------------------------------------------------------
    // Collision checks
    // -------------------------------------------------------------------------
    bool CheckSelfCollision() const;
    bool CheckWallCollision() const;
    bool IsOnPosition(Vector2 position) const;

    // -------------------------------------------------------------------------
    // Getters
    // -------------------------------------------------------------------------
    Vector2 GetHeadPosition() const;
    const std::deque<Vector2>& GetBody() const;
    Vector2 GetDirection() const;
    int GetLength() const;

private:
    std::deque<Vector2> body;       // All body segments (head is at front)
    Vector2 direction;               // Current movement direction: {1,0}=right, etc.
    bool shouldGrow;                 // If true, don't remove tail on next update
};
