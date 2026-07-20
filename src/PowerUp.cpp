// =============================================================================
// PowerUp.cpp — Power-up system implementation
// =============================================================================

#include "PowerUp.h"
#include "Constants.h"
#include <cmath>   // For sin() in animations

// =============================================================================
// Constructor — Nothing spawned yet
// =============================================================================
PowerUp::PowerUp()
    : isSpawned(false)
    , position{0, 0}
    , type(PowerUpType::SPEED_BOOST)
    , spawnTimer(0.0f)
    , lifetimeTimer(0.0f)
    , effectActive(false)
    , activeType(PowerUpType::SPEED_BOOST)
    , effectTimer(0.0f)
{
}

// =============================================================================
// Reset — Clear everything for a new game
// =============================================================================
void PowerUp::Reset() {
    isSpawned = false;
    spawnTimer = 0.0f;
    lifetimeTimer = 0.0f;
    effectActive = false;
    effectTimer = 0.0f;
}

// =============================================================================
// Update — Manage the spawn timer, lifetime, and active effect duration
// =============================================================================
// Three things happen here every frame:
//   1. If no power-up is on the grid, count up the spawn timer
//   2. If a power-up IS on the grid, count its lifetime (despawn if expired)
//   3. If an effect is active on the player, count its duration
void PowerUp::Update(float deltaTime,
                     const std::deque<Vector2>& snakeBody,
                     const std::vector<Vector2>& obstacles,
                     Vector2 foodPos) {
    // --- Handle spawn timing ---
    if (!isSpawned) {
        spawnTimer += deltaTime;
        if (spawnTimer >= POWERUP_SPAWN_INTERVAL) {
            SpawnAt(snakeBody, obstacles, foodPos);
            spawnTimer = 0.0f;
        }
    } else {
        // --- Handle lifetime of power-up on the grid ---
        lifetimeTimer += deltaTime;
        if (lifetimeTimer >= POWERUP_DURATION) {
            isSpawned = false;  // Despawn — player didn't pick it up in time
            lifetimeTimer = 0.0f;
        }
    }

    // --- Handle active effect duration ---
    if (effectActive) {
        effectTimer -= deltaTime;
        if (effectTimer <= 0.0f) {
            effectActive = false;  // Effect expired
            effectTimer = 0.0f;
        }
    }
}

// =============================================================================
// SpawnAt — Place a random power-up on the grid
// =============================================================================
void PowerUp::SpawnAt(const std::deque<Vector2>& snakeBody,
                      const std::vector<Vector2>& obstacles,
                      Vector2 foodPos) {
    // Choose a random type (0, 1, or 2)
    int typeIndex = GetRandomValue(0, 2);
    switch (typeIndex) {
        case 0: type = PowerUpType::SPEED_BOOST;      break;
        case 1: type = PowerUpType::SCORE_MULTIPLIER;  break;
        case 2: type = PowerUpType::SHRINK;            break;
    }

    // Find a valid position (not on snake, food, or obstacles)
    bool validPosition = false;
    while (!validPosition) {
        position.x = (float)GetRandomValue(0, CELL_COUNT - 1);
        position.y = (float)GetRandomValue(0, CELL_COUNT - 1);
        validPosition = true;

        // Check against food position
        if (position.x == foodPos.x && position.y == foodPos.y) {
            validPosition = false;
            continue;
        }

        // Check against snake body
        for (const auto& seg : snakeBody) {
            if (seg.x == position.x && seg.y == position.y) {
                validPosition = false;
                break;
            }
        }

        // Check against obstacles
        if (validPosition) {
            for (const auto& obs : obstacles) {
                if (obs.x == position.x && obs.y == position.y) {
                    validPosition = false;
                    break;
                }
            }
        }
    }

    isSpawned = true;
    lifetimeTimer = 0.0f;
}

// =============================================================================
// Draw — Render the power-up with type-specific color and a timer bar
// =============================================================================
void PowerUp::Draw(int cellSize, int gridOffsetX, int gridOffsetY) const {
    if (!isSpawned) return;

    float cs = (float)cellSize;
    float centerX = position.x * cs + gridOffsetX + cs / 2.0f;
    float centerY = position.y * cs + gridOffsetY + cs / 2.0f;

    Color color = GetColor(type);

    float pulse = sinf((float)GetTime() * 5.0f) * cs * 0.05f;
    float radius = cs * POWERUP_RADIUS_FRACTION + pulse;

    // Glow
    Color glowColor = {color.r, color.g, color.b, 40};
    DrawCircle((int)centerX, (int)centerY, radius + cs * 0.2f, glowColor);

    // Main circle
    DrawCircle((int)centerX, (int)centerY, radius, color);

    // Type letter
    const char* letter = "?";
    switch (type) {
        case PowerUpType::SPEED_BOOST:      letter = "S"; break;
        case PowerUpType::SCORE_MULTIPLIER: letter = "X"; break;
        case PowerUpType::SHRINK:           letter = "-"; break;
    }
    int fontSize = (int)(cs * 0.55f);
    int textW = MeasureText(letter, fontSize);
    DrawText(letter, (int)centerX - textW/2, (int)centerY - fontSize/2, fontSize, WHITE);

    // Lifetime bar
    float remainingFraction = 1.0f - (lifetimeTimer / POWERUP_DURATION);
    float barX = position.x * cs + gridOffsetX + 2;
    float barY = position.y * cs + gridOffsetY + cs - 4;
    float barW = (cs - 4) * remainingFraction;
    DrawRectangle((int)barX, (int)barY, (int)barW, 3, color);
}

// =============================================================================
// DrawEffectHUD — Show active power-up effect on the HUD
// =============================================================================
void PowerUp::DrawEffectHUD(int x, int y, int screenW) const {
    if (!effectActive) return;

    const char* label = "";
    Color color = WHITE;
    switch (activeType) {
        case PowerUpType::SPEED_BOOST:
            label = "SPEED BOOST";
            color = GetColor(PowerUpType::SPEED_BOOST);
            break;
        case PowerUpType::SCORE_MULTIPLIER:
            label = "2X SCORE";
            color = GetColor(PowerUpType::SCORE_MULTIPLIER);
            break;
        case PowerUpType::SHRINK:
            label = "SHRINK";
            color = GetColor(PowerUpType::SHRINK);
            break;
    }

    DrawText(label, x, y, 16, color);

    float fraction = effectTimer / POWERUP_DURATION;
    int barW = screenW / 8;
    DrawRectangle(x, y + 20, (int)(barW * fraction), 4, color);
    DrawRectangleLines(x, y + 20, barW, 4, {color.r, color.g, color.b, 100});
}

// =============================================================================
// CheckCollision — Did the snake eat the power-up?
// =============================================================================
bool PowerUp::CheckCollision(Vector2 snakeHead) {
    if (!isSpawned) return false;

    if (snakeHead.x == position.x && snakeHead.y == position.y) {
        // Activate the effect
        effectActive = true;
        activeType = type;
        effectTimer = POWERUP_DURATION;

        // Remove the power-up from the grid
        isSpawned = false;
        lifetimeTimer = 0.0f;

        return true;
    }
    return false;
}

// =============================================================================
// Effect query functions
// =============================================================================
bool PowerUp::IsSpeedBoostActive() const {
    return effectActive && activeType == PowerUpType::SPEED_BOOST;
}

bool PowerUp::IsScoreMultiplierActive() const {
    return effectActive && activeType == PowerUpType::SCORE_MULTIPLIER;
}

bool PowerUp::IsEffectActive() const {
    return effectActive;
}

PowerUpType PowerUp::GetActiveType() const {
    return activeType;
}

// =============================================================================
// GetColor — Returns the display color for each power-up type
// =============================================================================
Color PowerUp::GetColor(PowerUpType t) const {
    switch (t) {
        case PowerUpType::SPEED_BOOST:      return {0, 200, 255, 255};   // Cyan
        case PowerUpType::SCORE_MULTIPLIER: return {255, 215, 0, 255};   // Gold
        case PowerUpType::SHRINK:           return {180, 100, 255, 255}; // Purple
        default:                            return WHITE;
    }
}
