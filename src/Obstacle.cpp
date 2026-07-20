// =============================================================================
// Obstacle.cpp — Obstacle manager implementation
// =============================================================================

#include "Obstacle.h"
#include "Constants.h"
#include <cmath>  // For abs()

// =============================================================================
// Constructor
// =============================================================================
ObstacleManager::ObstacleManager() : enabled(false) {
}

// =============================================================================
// Generate — Create obstacles for the current difficulty
// =============================================================================
// We place obstacles at random grid positions, but we AVOID the center area
// where the snake starts. This gives the player a safe zone at the beginning.
void ObstacleManager::Generate(Difficulty difficulty,
                                const std::deque<Vector2>& snakeBody) {
    positions.clear();

    if (!enabled) return;  // Obstacle mode is off — do nothing

    // Determine how many obstacles based on difficulty
    int count = 0;
    switch (difficulty) {
        case Difficulty::EASY:   count = EASY_OBSTACLES;   break;
        case Difficulty::MEDIUM: count = MEDIUM_OBSTACLES;  break;
        case Difficulty::HARD:   count = HARD_OBSTACLES;    break;
    }

    // The center of the grid — we keep a safe zone around it
    float centerX = CELL_COUNT / 2.0f;
    float centerY = CELL_COUNT / 2.0f;
    float safeRadius = 5.0f;  // No obstacles within 5 cells of center

    int placed = 0;
    int maxAttempts = count * 20;  // Prevent infinite loop (very unlikely)
    int attempts = 0;

    while (placed < count && attempts < maxAttempts) {
        attempts++;

        float ox = (float)GetRandomValue(0, CELL_COUNT - 1);
        float oy = (float)GetRandomValue(0, CELL_COUNT - 1);

        // Skip if too close to center (safe zone for snake start)
        float dx = ox - centerX;
        float dy = oy - centerY;
        if (dx * dx + dy * dy < safeRadius * safeRadius) continue;

        // Skip if overlapping any snake segment
        bool onSnake = false;
        for (const auto& seg : snakeBody) {
            if (seg.x == ox && seg.y == oy) {
                onSnake = true;
                break;
            }
        }
        if (onSnake) continue;

        // Skip if overlapping an existing obstacle
        bool duplicate = false;
        for (const auto& obs : positions) {
            if (obs.x == ox && obs.y == oy) {
                duplicate = true;
                break;
            }
        }
        if (duplicate) continue;

        // Valid position — place the obstacle
        positions.push_back({ox, oy});
        placed++;
    }
}

// =============================================================================
// Draw — Render all obstacles as dark blocks with a border
// =============================================================================
void ObstacleManager::Draw(Color color, int cellSize, int gridOffsetX, int gridOffsetY) const {
    for (const auto& pos : positions) {
        float x = pos.x * cellSize + gridOffsetX;
        float y = pos.y * cellSize + gridOffsetY;

        // Draw filled rectangle with rounded corners for a modern look
        DrawRectangleRounded(
            {x + 2, y + 2, (float)cellSize - 4, (float)cellSize - 4},
            0.3f, 6, color
        );
        // Subtle darker border
        Color borderColor = {(unsigned char)(color.r/2), (unsigned char)(color.g/2),
                             (unsigned char)(color.b/2), 180};
        DrawRectangleRoundedLines(
            {x + 2, y + 2, (float)cellSize - 4, (float)cellSize - 4},
            0.3f, 6, 1.0f, borderColor
        );
    }
}

// =============================================================================
// CheckCollision — Is the given position on any obstacle?
// =============================================================================
bool ObstacleManager::CheckCollision(Vector2 position) const {
    if (!enabled) return false;

    for (const auto& obs : positions) {
        if (obs.x == position.x && obs.y == position.y) {
            return true;
        }
    }
    return false;
}

// =============================================================================
// Getters
// =============================================================================
const std::vector<Vector2>& ObstacleManager::GetPositions() const {
    return positions;
}

void ObstacleManager::Clear() {
    positions.clear();
}

bool ObstacleManager::IsEnabled() const {
    return enabled;
}

void ObstacleManager::SetEnabled(bool en) {
    enabled = en;
}
