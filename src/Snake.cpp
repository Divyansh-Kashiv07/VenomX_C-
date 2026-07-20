// =============================================================================
// Snake.cpp — Snake class implementation with modern visual rendering
// =============================================================================
// The snake is drawn as smooth, connected rounded segments with:
//   - Head-to-tail gradient (vivid color at head, fading to dark at tail)
//   - Glow aura around the head
//   - Eyes on the head (white circles with dark pupils)
//   - Glossy highlight on each segment
//   - Overlapping rounded rectangles for a smooth, organic look
//
// The movement logic is unchanged — grid-based, one cell per tick.
// Only the DRAWING is upgraded to look modern and premium.
// =============================================================================

#include "Snake.h"
#include "Constants.h"
#include <cmath>   // For sin, cos used in eye positioning

// =============================================================================
// Constructor — Set up the snake at the center of the grid
// =============================================================================
Snake::Snake() {
    Reset();
}

// =============================================================================
// Reset — Return the snake to its starting state
// =============================================================================
void Snake::Reset() {
    body.clear();

    int centerX = CELL_COUNT / 2;
    int centerY = CELL_COUNT / 2;

    body.push_back({(float)centerX,     (float)centerY});  // Head
    body.push_back({(float)(centerX-1), (float)centerY});  // Body
    body.push_back({(float)(centerX-2), (float)centerY});  // Tail

    direction = {1, 0};
    shouldGrow = false;
}

// =============================================================================
// Update — Move the snake one cell in the current direction
// =============================================================================
void Snake::Update() {
    Vector2 newHead = {
        body.front().x + direction.x,
        body.front().y + direction.y
    };

    body.push_front(newHead);

    if (shouldGrow) {
        shouldGrow = false;
    } else {
        body.pop_back();
    }
}

// =============================================================================
// Draw — Modern premium snake rendering
// =============================================================================
// VISUAL DESIGN:
//   - Each segment is a rounded rectangle that overlaps its neighbors slightly
//   - Color gradient from head (vivid) to tail (dark) using linear interpolation
//   - Head has a glowing aura (semi-transparent larger circle)
//   - Head has eyes that follow the movement direction
//   - Each segment has a small glossy highlight (brightness spot)
//
// We receive headColor and bodyColor from the theme. The gradient interpolates
// from headColor at segment 0 to a very dark version of bodyColor at the tail.
void Snake::Draw(Color headColor, Color bodyColor, int cellSize, int gridOffsetX, int gridOffsetY) const {
    int count = (int)body.size();
    if (count == 0) return;

    float cs = (float)cellSize;
    float padding = cs * 0.08f;  // Small padding between segment and cell edge
    float segSize = cs - padding * 2.0f;

    // --- Draw body segments (back to front, so head is on top) ---
    for (int i = count - 1; i >= 0; i--) {
        float x = body[i].x * cs + gridOffsetX + padding;
        float y = body[i].y * cs + gridOffsetY + padding;

        // Calculate gradient: headColor at i=0, fading to very dark at tail
        float t = (count > 1) ? (float)i / (float)(count - 1) : 0.0f;

        // Interpolate color from headColor toward near-black
        unsigned char r = (unsigned char)(headColor.r * (1.0f - t * 0.85f));
        unsigned char g = (unsigned char)(headColor.g * (1.0f - t * 0.92f));
        unsigned char b = (unsigned char)(headColor.b * (1.0f - t * 0.85f));
        Color segColor = {r, g, b, 255};

        // Draw the main segment (rounded rectangle)
        DrawRectangleRounded(
            {x, y, segSize, segSize},
            0.5f,    // Roundness — smooth rounded look
            8,       // Corner segments
            segColor
        );

        // Draw glossy highlight on each segment (small bright ellipse near top-left)
        if (i < count - 1) {  // Skip highlight on the very last tail segment
            Color highlight = {
                (unsigned char)(segColor.r + (255 - segColor.r) / 3),
                (unsigned char)(segColor.g + (255 - segColor.g) / 3),
                (unsigned char)(segColor.b + (255 - segColor.b) / 3),
                60
            };
            DrawCircle((int)(x + segSize * 0.3f), (int)(y + segSize * 0.3f),
                       segSize * 0.15f, highlight);
        }
    }

    // --- Draw head glow aura ---
    {
        float headX = body[0].x * cs + gridOffsetX + cs / 2.0f;
        float headY = body[0].y * cs + gridOffsetY + cs / 2.0f;

        // Outer glow (large, very transparent)
        Color glow1 = {headColor.r, headColor.g, headColor.b, 25};
        DrawCircle((int)headX, (int)headY, cs * 0.9f, glow1);

        // Inner glow (smaller, slightly more visible)
        Color glow2 = {headColor.r, headColor.g, headColor.b, 40};
        DrawCircle((int)headX, (int)headY, cs * 0.65f, glow2);
    }

    // --- Draw eyes on the head ---
    {
        float headX = body[0].x * cs + gridOffsetX;
        float headY = body[0].y * cs + gridOffsetY;
        float eyeRadius = cs * 0.11f;
        float pupilRadius = cs * 0.06f;

        // Position eyes based on movement direction
        float eyeOffX = 0.0f, eyeOffY = 0.0f;
        float eye1X, eye1Y, eye2X, eye2Y;

        if (direction.x == 1) {        // Moving right
            eye1X = headX + cs * 0.65f; eye1Y = headY + cs * 0.28f;
            eye2X = headX + cs * 0.65f; eye2Y = headY + cs * 0.62f;
            eyeOffX = pupilRadius * 0.4f;
        } else if (direction.x == -1) { // Moving left
            eye1X = headX + cs * 0.25f; eye1Y = headY + cs * 0.28f;
            eye2X = headX + cs * 0.25f; eye2Y = headY + cs * 0.62f;
            eyeOffX = -pupilRadius * 0.4f;
        } else if (direction.y == -1) { // Moving up
            eye1X = headX + cs * 0.28f; eye1Y = headY + cs * 0.25f;
            eye2X = headX + cs * 0.62f; eye2Y = headY + cs * 0.25f;
            eyeOffY = -pupilRadius * 0.4f;
        } else {                        // Moving down
            eye1X = headX + cs * 0.28f; eye1Y = headY + cs * 0.65f;
            eye2X = headX + cs * 0.62f; eye2Y = headY + cs * 0.65f;
            eyeOffY = pupilRadius * 0.4f;
        }

        // White of the eye
        DrawCircle((int)eye1X, (int)eye1Y, eyeRadius, {255, 255, 255, 230});
        DrawCircle((int)eye2X, (int)eye2Y, eyeRadius, {255, 255, 255, 230});

        // Dark pupil (shifted slightly in the direction of movement)
        DrawCircle((int)(eye1X + eyeOffX), (int)(eye1Y + eyeOffY),
                   pupilRadius, {10, 10, 10, 255});
        DrawCircle((int)(eye2X + eyeOffX), (int)(eye2Y + eyeOffY),
                   pupilRadius, {10, 10, 10, 255});
    }
}

// =============================================================================
// SetDirection — Change movement direction (with reversal prevention)
// =============================================================================
void Snake::SetDirection(Vector2 newDirection) {
    if (direction.x + newDirection.x != 0 || direction.y + newDirection.y != 0) {
        direction = newDirection;
    }
}

// =============================================================================
// Grow — Set the flag so the next Update() doesn't remove the tail
// =============================================================================
void Snake::Grow() {
    shouldGrow = true;
}

// =============================================================================
// Shrink — Remove segments from the tail (power-up effect)
// =============================================================================
void Snake::Shrink(int amount) {
    for (int i = 0; i < amount && (int)body.size() > 2; i++) {
        body.pop_back();
    }
}

// =============================================================================
// CheckSelfCollision — Did the head run into the body?
// =============================================================================
bool Snake::CheckSelfCollision() const {
    Vector2 head = body.front();
    for (int i = 1; i < (int)body.size(); i++) {
        if (head.x == body[i].x && head.y == body[i].y) {
            return true;
        }
    }
    return false;
}

// =============================================================================
// CheckWallCollision — Did the head go outside the grid?
// =============================================================================
bool Snake::CheckWallCollision() const {
    Vector2 head = body.front();
    return (head.x < 0 || head.x >= CELL_COUNT ||
            head.y < 0 || head.y >= CELL_COUNT);
}

// =============================================================================
// IsOnPosition — Is any part of the snake at the given grid position?
// =============================================================================
bool Snake::IsOnPosition(Vector2 position) const {
    for (const auto& segment : body) {
        if (segment.x == position.x && segment.y == position.y) {
            return true;
        }
    }
    return false;
}

// =============================================================================
// Getters
// =============================================================================

Vector2 Snake::GetHeadPosition() const {
    return body.front();
}

const std::deque<Vector2>& Snake::GetBody() const {
    return body;
}

Vector2 Snake::GetDirection() const {
    return direction;
}

int Snake::GetLength() const {
    return (int)body.size();
}
