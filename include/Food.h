// =============================================================================
// Food.h — The Food class (what the snake eats to grow)
// =============================================================================
// Food appears as a single cell on the grid. When the snake's head moves onto
// the food's position, the snake grows and the food respawns at a new random
// location. The food position must be valid — not on the snake or obstacles.
//
// CONCEPT: Random number generation
//   We use GetRandomValue() from raylib, which generates a random integer
//   in a given range. This is simpler than C++'s <random> library and
//   perfectly fine for a game.
// =============================================================================

#pragma once

#include "raylib.h"
#include <vector>
#include <deque>

class Food {
public:
    // -------------------------------------------------------------------------
    // Constructor — Places food at a random valid position
    // -------------------------------------------------------------------------
    Food();

    // -------------------------------------------------------------------------
    // Spawn — Generate a new random position for the food
    // -------------------------------------------------------------------------
    // Parameters:
    //   snakeBody  — positions occupied by the snake (can't place food there)
    //   obstacles  — positions occupied by obstacles (can't place food there)
    //
    // It keeps generating random positions until it finds one that's NOT
    // occupied by the snake or an obstacle. This guarantees valid placement.
    void Spawn(const std::deque<Vector2>& snakeBody,
               const std::vector<Vector2>& obstacles);

    // -------------------------------------------------------------------------
    // Draw — Render the food on screen with a pulsing animation
    // -------------------------------------------------------------------------
    // The food "pulses" (grows and shrinks) to draw the player's attention.
    // We use sin() with the current time to create a smooth oscillation.
    void Draw(Color color, int cellSize, int gridOffsetX, int gridOffsetY) const;

    // -------------------------------------------------------------------------
    // GetPosition — Returns the food's current grid position
    // -------------------------------------------------------------------------
    Vector2 GetPosition() const;

private:
    Vector2 position;    // Current grid position (column, row)
};
