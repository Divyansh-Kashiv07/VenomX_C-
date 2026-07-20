// =============================================================================
// Obstacle.h — Static obstacles on the game grid
// =============================================================================
// In obstacle mode, static blocks are placed on the grid at the start of each
// game. If the snake collides with any obstacle, the game ends — just like
// hitting a wall. The number of obstacles depends on the difficulty level.
//
// CONCEPT: Collision detection (exam topic!)
//   We check if the snake's head position matches any obstacle position.
//   Since both are on a grid, this is simple equality comparison of
//   x and y coordinates — no complex math needed.
// =============================================================================

#pragma once

#include "raylib.h"
#include "GameState.h"    // For Difficulty enum
#include <vector>
#include <deque>

class ObstacleManager {
public:
    // -------------------------------------------------------------------------
    // Constructor
    // -------------------------------------------------------------------------
    ObstacleManager();

    // -------------------------------------------------------------------------
    // Generate — Create obstacles for the current difficulty
    // -------------------------------------------------------------------------
    // Places a set number of obstacles at random positions on the grid,
    // avoiding the snake's starting area (center of the grid).
    // The count depends on difficulty: Easy=5, Medium=10, Hard=18
    void Generate(Difficulty difficulty, const std::deque<Vector2>& snakeBody);

    // -------------------------------------------------------------------------
    // Draw — Render all obstacles on the grid
    // -------------------------------------------------------------------------
    void Draw(Color color, int cellSize, int gridOffsetX, int gridOffsetY) const;

    // -------------------------------------------------------------------------
    // CheckCollision — Check if a position hits any obstacle
    // -------------------------------------------------------------------------
    // Returns true if the given position matches any obstacle's position.
    bool CheckCollision(Vector2 position) const;

    // -------------------------------------------------------------------------
    // GetPositions — Get all obstacle positions (used by Food/PowerUp spawning)
    // -------------------------------------------------------------------------
    const std::vector<Vector2>& GetPositions() const;

    // -------------------------------------------------------------------------
    // Clear — Remove all obstacles (called when starting a new game)
    // -------------------------------------------------------------------------
    void Clear();

    // -------------------------------------------------------------------------
    // IsEnabled / SetEnabled — Toggle obstacle mode on/off
    // -------------------------------------------------------------------------
    bool IsEnabled() const;
    void SetEnabled(bool enabled);

private:
    std::vector<Vector2> positions;  // All obstacle positions on the grid
    bool enabled;                     // Is obstacle mode turned on?
};
