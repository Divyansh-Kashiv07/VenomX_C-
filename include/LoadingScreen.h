// =============================================================================
// LoadingScreen.h — 3D Ballpit transition screen
// =============================================================================

#pragma once

#include "raylib.h"
#include <vector>

#include "ThemeManager.h"

struct Ball {
    Vector3 position;
    Vector3 velocity;
    float radius;
    float colorLerp; // 0.0 to 1.0 to mix between theme colors
};

class LoadingScreen {
public:
    LoadingScreen();
    ~LoadingScreen();

    // Initialize the 3D ballpit
    void Init();

    // Update ball physics
    void Update(float dt, int screenW, int screenH);

    // Draw the 3D ballpit and UI text
    void Draw(int screenW, int screenH, const Theme& theme) const;

private:
    bool isInitialized;
    Camera3D camera;
    std::vector<Ball> balls;
    
    // Config based on user's React component
    int count;
    float gravity;
    float friction;
    float wallBounce;
    float maxVelocity;
    
    // Bounds for the box
    float boundX, boundY, boundZ;
};
