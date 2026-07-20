// =============================================================================
// Food.cpp — Food class implementation (Apple-shaped rendering)
// =============================================================================
// The food is drawn as a stylized APPLE instead of a plain circle:
//   - Main body: red circle (from theme color)
//   - Leaf: small green triangle on top
//   - Stem: thin dark brown line
//   - Glossy highlight: small white circle for shiny look
//   - Pulsing animation: gentle size oscillation using sin(time)
//   - Glow ring: semi-transparent circle underneath for atmosphere
// =============================================================================

#include "Food.h"
#include "Constants.h"
#include <cmath>    // For sin() used in the pulsing animation

// =============================================================================
// Constructor — Place food at a default position (will be respawned immediately)
// =============================================================================
Food::Food() : position{5, 5} {
}

// =============================================================================
// Spawn — Generate a new random position that doesn't overlap anything
// =============================================================================
void Food::Spawn(const std::deque<Vector2>& snakeBody,
                 const std::vector<Vector2>& obstacles) {
    bool validPosition = false;

    while (!validPosition) {
        position.x = (float)GetRandomValue(0, CELL_COUNT - 1);
        position.y = (float)GetRandomValue(0, CELL_COUNT - 1);

        validPosition = true;

        for (const auto& segment : snakeBody) {
            if (segment.x == position.x && segment.y == position.y) {
                validPosition = false;
                break;
            }
        }

        if (validPosition) {
            for (const auto& obs : obstacles) {
                if (obs.x == position.x && obs.y == position.y) {
                    validPosition = false;
                    break;
                }
            }
        }
    }
}

// =============================================================================
// Draw — Render the food as a stylized apple with pulsing animation
// =============================================================================
// Parameters now include cellSize and grid offsets for fullscreen scaling.
void Food::Draw(Color color, int cellSize, int gridOffsetX, int gridOffsetY) const {
    float cs = (float)cellSize;

    // Convert grid position to pixel center
    float centerX = position.x * cs + gridOffsetX + cs / 2.0f;
    float centerY = position.y * cs + gridOffsetY + cs / 2.0f;

    // Pulsing radius animation
    float pulse = sinf((float)GetTime() * PULSE_SPEED) * cs * 0.04f;
    float radius = cs * FOOD_RADIUS_FRACTION + pulse;

    // --- Glow ring underneath (atmospheric effect) ---
    Color glowColor = {color.r, color.g, color.b, 30};
    DrawCircle((int)centerX, (int)centerY, radius + cs * 0.25f, glowColor);
    Color glowColor2 = {color.r, color.g, color.b, 50};
    DrawCircle((int)centerX, (int)centerY, radius + cs * 0.12f, glowColor2);

    // --- Main apple body (slightly wider than tall for apple shape) ---
    // Draw as two overlapping circles to create a slight apple silhouette
    float bodyRadius = radius * 1.05f;
    DrawCircle((int)(centerX - radius * 0.12f), (int)(centerY + radius * 0.05f),
               bodyRadius, color);
    DrawCircle((int)(centerX + radius * 0.12f), (int)(centerY + radius * 0.05f),
               bodyRadius, color);
    // Fill the center
    DrawCircle((int)centerX, (int)(centerY + radius * 0.08f), bodyRadius * 0.95f, color);

    // --- Small indent at top (apple dimple) ---
    Color dimpleColor = {
        (unsigned char)(color.r * 0.7f),
        (unsigned char)(color.g * 0.6f),
        (unsigned char)(color.b * 0.6f),
        120
    };
    DrawCircle((int)centerX, (int)(centerY - radius * 0.5f),
               radius * 0.25f, dimpleColor);

    // --- Stem (thin brown line on top) ---
    Color stemColor = {90, 60, 30, 255};
    DrawLineEx(
        {centerX, centerY - radius * 0.55f},
        {centerX + radius * 0.1f, centerY - radius * 1.0f},
        cs * 0.06f, stemColor
    );

    // --- Leaf (small green shape next to stem) ---
    Color leafColor = {50, 180, 50, 220};
    // Draw leaf as a small rotated ellipse (approximated with two triangles)
    Vector2 leafBase = {centerX + radius * 0.15f, centerY - radius * 0.85f};
    Vector2 leafTip  = {centerX + radius * 0.55f, centerY - radius * 1.1f};
    Vector2 leafMid  = {centerX + radius * 0.35f, centerY - radius * 0.65f};
    DrawTriangle(leafBase, leafTip, leafMid, leafColor);
    // Mirror leaf slightly
    Vector2 leafMid2 = {centerX + radius * 0.4f, centerY - radius * 1.0f};
    DrawTriangle(leafBase, leafMid2,
                 {centerX + radius * 0.15f, centerY - radius * 1.05f}, leafColor);

    // --- Glossy highlight (white shiny spot) ---
    Color highlight = {255, 255, 255, 80};
    DrawCircle((int)(centerX - radius * 0.25f), (int)(centerY - radius * 0.15f),
               radius * 0.2f, highlight);
    // Smaller brighter spot
    Color highlight2 = {255, 255, 255, 120};
    DrawCircle((int)(centerX - radius * 0.22f), (int)(centerY - radius * 0.2f),
               radius * 0.1f, highlight2);
}

// =============================================================================
// GetPosition — Simple getter
// =============================================================================
Vector2 Food::GetPosition() const {
    return position;
}
