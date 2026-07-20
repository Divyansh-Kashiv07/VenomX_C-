// =============================================================================
// LoadingScreen.cpp — Implementation of the 3D Ballpit transition
// =============================================================================

#include "LoadingScreen.h"
#include "UI.h"
#include "Constants.h"
#include "raymath.h"
#include <cmath>
#include <algorithm>

LoadingScreen::LoadingScreen() : isInitialized(false) {
    count = 100;
    gravity = 0.01f;
    friction = 0.9975f;
    wallBounce = 0.95f;
    maxVelocity = 0.25f; // Slightly higher max velocity for better popping
    
    boundX = 6.0f;
    boundY = 6.0f;
    boundZ = 3.0f;
}

LoadingScreen::~LoadingScreen() {
}

void LoadingScreen::Init() {
    balls.clear();
    for (int i = 0; i < count; i++) {
        Ball b;
        b.position.x = (float)GetRandomValue(-boundX*100, boundX*100) / 100.0f;
        b.position.y = (float)GetRandomValue(-boundY*100, boundY*100) / 100.0f;
        b.position.z = (float)GetRandomValue(-boundZ*100, boundZ*100) / 100.0f;
        
        b.velocity.x = 0.0f;
        b.velocity.y = 0.0f;
        b.velocity.z = 0.0f;
        
        b.radius = (float)GetRandomValue(40, 90) / 100.0f; // 0.4 to 0.9
        b.colorLerp = (float)GetRandomValue(0, 100) / 100.0f;
        
        balls.push_back(b);
    }
    
    // Setup 3D camera
    camera.position = (Vector3){ 0.0f, 0.0f, 20.0f }; // Look from far back
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };    // Look at origin
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };        // Y is up
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    isInitialized = true;
}

void LoadingScreen::Update(float dt, int screenW, int screenH) {
    if (!isInitialized) return;
    
    float fpsAdj = dt * 60.0f; // Adjusts magic numbers from 60fps base

    // Physics Update
    for (size_t i = 0; i < balls.size(); i++) {
        Ball& b = balls[i];
        
        // Gravity
        b.velocity.y -= gravity * b.radius * fpsAdj;
        
        // Friction
        b.velocity = Vector3Scale(b.velocity, powf(friction, fpsAdj));
        
        // Max Velocity constraint
        float speed = Vector3Length(b.velocity);
        if (speed > maxVelocity) {
            b.velocity = Vector3Scale(b.velocity, maxVelocity / speed);
        }
        
        // Apply velocity
        b.position = Vector3Add(b.position, Vector3Scale(b.velocity, fpsAdj));
    }
    
    // Collisions
    for (size_t i = 0; i < balls.size(); i++) {
        Ball& b = balls[i];
        for (size_t j = i + 1; j < balls.size(); j++) {
            Ball& other = balls[j];
            Vector3 diff = Vector3Subtract(other.position, b.position);
            float dist = Vector3Length(diff);
            float sumRadius = b.radius + other.radius;
            
            if (dist < sumRadius && dist > 0.001f) {
                float overlap = sumRadius - dist;
                Vector3 normal = Vector3Normalize(diff);
                Vector3 correction = Vector3Scale(normal, overlap * 0.5f);
                
                b.position = Vector3Subtract(b.position, correction);
                other.position = Vector3Add(other.position, correction);
                
                Vector3 relVel = Vector3Subtract(other.velocity, b.velocity);
                float velAlongNormal = Vector3DotProduct(relVel, normal);
                if (velAlongNormal < 0) {
                    Vector3 impulse = Vector3Scale(normal, velAlongNormal * 0.5f);
                    b.velocity = Vector3Add(b.velocity, impulse);
                    other.velocity = Vector3Subtract(other.velocity, impulse);
                }
            }
        }
        
        // Bounds collisions
        if (std::abs(b.position.x) + b.radius > boundX) {
            b.position.x = (b.position.x > 0 ? 1 : -1) * (boundX - b.radius);
            b.velocity.x = -b.velocity.x * wallBounce;
        }
        if (b.position.y - b.radius < -boundY) {
            b.position.y = -boundY + b.radius;
            b.velocity.y = -b.velocity.y * wallBounce;
        }
        
        float maxZBound = std::max(boundZ, 1.0f);
        if (std::abs(b.position.z) + b.radius > maxZBound) {
            b.position.z = (b.position.z > 0 ? 1 : -1) * (maxZBound - b.radius);
            b.velocity.z = -b.velocity.z * wallBounce;
        }
    }
}

static Color LerpColor(Color a, Color b, float t) {
    return {
        (unsigned char)(a.r + (b.r - a.r) * t),
        (unsigned char)(a.g + (b.g - a.g) * t),
        (unsigned char)(a.b + (b.b - a.b) * t),
        (unsigned char)(a.a + (b.a - a.a) * t)
    };
}

void LoadingScreen::Draw(int screenW, int screenH, const Theme& theme) const {
    if (!isInitialized) return;

    BeginMode3D(camera);
    
    // Draw subtle bounding box back wall
    DrawCubeWires((Vector3){0, 0, -boundZ}, boundX*2, boundY*2, 0.1f, {theme.gridLine.r, theme.gridLine.g, theme.gridLine.b, 50});

    for (const auto& b : balls) {
        Color drawCol = LerpColor(theme.textPrimary, theme.accent, b.colorLerp);
        
        DrawSphere(b.position, b.radius, drawCol);
        // Wireframe overlay for 3D definition
        DrawSphereWires(b.position, b.radius, 8, 8, {0, 0, 0, 100});
    }
    
    EndMode3D();

    float time = (float)GetTime();
    float pulse = (sinf(time * 6.0f) + 1.0f) * 0.5f;
    Color textColor = {theme.accent.r, theme.accent.g, theme.accent.b, (unsigned char)(150 + 105 * pulse)};
    
    int fontSize = 36;
    int textW = MeasureText("LOADING...", fontSize);
    DrawText("LOADING...", (screenW - textW) / 2, screenH * 0.85f, fontSize, textColor);
}
