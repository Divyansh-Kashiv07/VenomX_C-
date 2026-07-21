// =============================================================================
// Game.cpp — Master game class implementation (Modern Overhaul)
// =============================================================================

#include "Game.h"
#include "UI.h"
#include "Constants.h"
#include <cmath>
#include <algorithm>

// =============================================================================
// Constructor — Initialize everything
// =============================================================================
Game::Game()
    : currentState(GameState::TITLE)
    , currentDifficulty(Difficulty::MEDIUM)
    , moveTimer(0.0f)
    , tickInterval(MEDIUM_TICK_INTERVAL)
    , fadeAlpha(1.0f)
    , titleTimer(0.0f)
    , loadingTimer(0.0f)
    , newHighScore(false)
    , menuSelection(0)
    , difficultySelection(1)
    , settingsSelection(0)
    , gameTime(0.0f)
    , displayedScore(0.0f)
    , scorePopTimer(0.0f)
    , isFullscreen(true)
{
    // Start windowed first to get monitor info
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(DEFAULT_SCREEN_WIDTH, DEFAULT_SCREEN_HEIGHT, "VenomX - Modern Snake");
    
    // Go borderless fullscreen on the primary monitor
    int monitor = GetCurrentMonitor();
    screenW = GetMonitorWidth(monitor);
    screenH = GetMonitorHeight(monitor);
    SetWindowSize(screenW, screenH);
    ToggleFullscreen(); // Go fullscreen

    SetTargetFPS(TARGET_FPS);
    
    // Calculate initial grid size
    float playAreaSize = screenH * 0.85f;
    cellSize = (int)(playAreaSize / CELL_COUNT);
    gridOffsetX = (screenW - (cellSize * CELL_COUNT)) / 2;
    gridOffsetY = (screenH - (cellSize * CELL_COUNT)) / 2 + 30;

    audioManager.Init();
    
    // Initialize background vortex
    background.Reinit(screenW, screenH);
}

// =============================================================================
// Destructor
// =============================================================================
Game::~Game() {
    audioManager.Shutdown();
    CloseWindow();
}

// =============================================================================
// Run — The main game loop
// =============================================================================
void Game::Run() {
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        // Handle F11 Fullscreen toggle
        if (IsKeyPressed(KEY_F11)) {
            ToggleFullscreen();
            isFullscreen = !isFullscreen;
            if (isFullscreen) {
                int monitor = GetCurrentMonitor();
                screenW = GetMonitorWidth(monitor);
                screenH = GetMonitorHeight(monitor);
                SetWindowSize(screenW, screenH);
            } else {
                screenW = DEFAULT_SCREEN_WIDTH;
                screenH = DEFAULT_SCREEN_HEIGHT;
                SetWindowSize(screenW, screenH);
            }
            
            // Recalculate grid sizing
            float playAreaSize = screenH * 0.85f;
            cellSize = (int)(playAreaSize / CELL_COUNT);
            gridOffsetX = (screenW - (cellSize * CELL_COUNT)) / 2;
            gridOffsetY = (screenH - (cellSize * CELL_COUNT)) / 2 + 30;
            
            background.Reinit(screenW, screenH);
        }

        // Update dynamic screen size if resized
        if (IsWindowResized() && !isFullscreen) {
            screenW = GetScreenWidth();
            screenH = GetScreenHeight();
            
            float playAreaSize = screenH * 0.85f;
            cellSize = (int)(playAreaSize / CELL_COUNT);
            gridOffsetX = (screenW - (cellSize * CELL_COUNT)) / 2;
            gridOffsetY = (screenH - (cellSize * CELL_COUNT)) / 2 + 30;
            
            background.Reinit(screenW, screenH);
        }

        background.Update(dt, screenW, screenH);
        audioManager.UpdateMusic();

        if (fadeAlpha > 0.0f) {
            fadeAlpha -= dt * MENU_FADE_SPEED;
            if (fadeAlpha < 0.0f) fadeAlpha = 0.0f;
        }

        switch (currentState) {
            case GameState::TITLE:             UpdateTitle();           break;
            case GameState::MENU:              UpdateMenu();            break;
            case GameState::DIFFICULTY_SELECT: UpdateDifficultySelect(); break;
            case GameState::SETTINGS:          UpdateSettings();        break;
            case GameState::LOADING:           UpdateLoading();         break;
            case GameState::GAMEPLAY:          UpdateGameplay();        break;
            case GameState::PAUSED:            UpdatePaused();          break;
            case GameState::GAME_OVER:         UpdateGameOver();        break;
            case GameState::LEADERBOARD:       UpdateLeaderboard();     break;
        }

        BeginDrawing();
        const Theme& theme = themeManager.GetTheme();
        ClearBackground(theme.background);

        switch (currentState) {
            case GameState::TITLE:             DrawTitle();             break;
            case GameState::MENU:              DrawMenu();              break;
            case GameState::DIFFICULTY_SELECT: DrawDifficultySelect();  break;
            case GameState::SETTINGS:          DrawSettings();          break;
            case GameState::LOADING:           DrawLoading();           break;
            case GameState::GAMEPLAY:          DrawGameplay();          break;
            case GameState::PAUSED:            DrawPaused();            break;
            case GameState::GAME_OVER:         DrawGameOver();          break;
            case GameState::LEADERBOARD:       DrawLeaderboard();       break;
        }

        DrawFadeOverlay(fadeAlpha, screenW, screenH);
        EndDrawing();
    }
}

// =============================================================================
// TITLE SCREEN
// =============================================================================
void Game::UpdateTitle() {
    titleTimer += GetFrameTime();
    if (titleTimer > 1.0f && (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE) ||
        IsKeyPressed(KEY_ESCAPE))) {
        ChangeState(GameState::MENU);
    }
    if (titleTimer > 4.0f) {
        ChangeState(GameState::MENU);
    }
}

void Game::DrawTitle() {
    const Theme& theme = themeManager.GetTheme();
    background.Draw(screenW, screenH, theme.vortexBaseHue, theme.vortexRangeHue);

    float textAlpha = std::min(titleTimer / 1.5f, 1.0f);
    unsigned char alpha = (unsigned char)(255 * textAlpha);

    Color titleColor = {theme.accent.r, theme.accent.g, theme.accent.b, alpha};
    Color glowColor = {theme.accent.r, theme.accent.g, theme.accent.b, (unsigned char)(alpha / 4)};
    
    DrawGlowTitle("VenomX", screenH / 2 - 60, 90, titleColor, glowColor);

    if (titleTimer > 1.0f) {
        float subAlpha = std::min((titleTimer - 1.0f) / 1.0f, 1.0f);
        Color subColor = {theme.textSecondary.r, theme.textSecondary.g,
                          theme.textSecondary.b, (unsigned char)(255 * subAlpha)};
        DrawCenteredTextEx("A Modern Snake Experience", screenW / 2, screenH / 2 + 40, 24, subColor);
    }

    if (titleTimer > 2.0f) {
        float blink = (float)sin(GetTime() * 3.0) > 0 ? 1.0f : 0.3f;
        Color promptColor = {theme.textSecondary.r, theme.textSecondary.g,
                             theme.textSecondary.b, (unsigned char)(200 * blink)};
        DrawCenteredTextEx("Press ENTER to start", screenW / 2, screenH - 100, 20, promptColor);
    }
}

// =============================================================================
// MAIN MENU
// =============================================================================
void Game::UpdateMenu() {
    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
        menuSelection--;
        if (menuSelection < 0) menuSelection = 4;
    }
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
        menuSelection++;
        if (menuSelection > 4) menuSelection = 0;
    }

    bool actionTriggered = IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE);

    // Mouse interaction
    Vector2 mousePos = GetMousePosition();
    float startY = screenH * 0.35f;
    float startX = (screenW - BUTTON_WIDTH) / 2.0f;
    for (int i = 0; i < 5; i++) {
        Rectangle btnRec = { startX, startY + i * (BUTTON_HEIGHT + BUTTON_SPACING), BUTTON_WIDTH, BUTTON_HEIGHT };
        if (CheckCollisionPointRec(mousePos, btnRec)) {
            menuSelection = i;
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                actionTriggered = true;
            }
        }
    }

    if (actionTriggered) {
        switch (menuSelection) {
            case 0: 
                loadingScreen.Init(); 
                loadingTimer = 0.0f;
                ChangeState(GameState::LOADING); 
                break;
            case 1: ChangeState(GameState::DIFFICULTY_SELECT); break;
            case 2: ChangeState(GameState::SETTINGS); break;
            case 3: ChangeState(GameState::LEADERBOARD); break;
            case 4: CloseWindow(); break; // Exit
        }
    }
}

void Game::DrawMenu() {
    const Theme& theme = themeManager.GetTheme();
    background.DrawMenuBackground(screenW, screenH, theme.vortexBaseHue, theme.vortexRangeHue);

    DrawGlowTitle("VenomX", screenH * 0.15f, 75, theme.accent,
                  {theme.accent.r, theme.accent.g, theme.accent.b, 30});

    std::vector<MenuItem> items = {
        {"Play Game",   menuSelection == 0},
        {"Difficulty",  menuSelection == 1},
        {"Settings",    menuSelection == 2},
        {"Leaderboard", menuSelection == 3},
        {"Exit Game",   menuSelection == 4}
    };

    DrawModernMenu(items, screenH * 0.35f, screenW, screenH, theme);

    const char* diffText = "Medium";
    switch (currentDifficulty) {
        case Difficulty::EASY:   diffText = "Easy";   break;
        case Difficulty::MEDIUM: diffText = "Medium"; break;
        case Difficulty::HARD:   diffText = "Hard";   break;
    }
    DrawCenteredTextEx(TextFormat("Difficulty: %s | Theme: %s",
                     diffText, themeManager.GetThemeName().c_str()),
                     screenW / 2, screenH - 50, 18, theme.textSecondary);
}

// =============================================================================
// DIFFICULTY SELECT
// =============================================================================
void Game::UpdateDifficultySelect() {
    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
        difficultySelection--;
        if (difficultySelection < 0) difficultySelection = 2;
    }
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
        difficultySelection++;
        if (difficultySelection > 2) difficultySelection = 0;
    }

    bool actionTriggered = IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE);

    // Mouse interaction
    Vector2 mousePos = GetMousePosition();
    float startY = screenH * 0.35f;
    float startX = (screenW - BUTTON_WIDTH) / 2.0f;
    for (int i = 0; i < 3; i++) {
        Rectangle btnRec = { startX, startY + i * (BUTTON_HEIGHT + 45.0f), BUTTON_WIDTH, BUTTON_HEIGHT };
        if (CheckCollisionPointRec(mousePos, btnRec)) {
            difficultySelection = i;
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                actionTriggered = true;
            }
        }
    }

    if (actionTriggered) {
        switch (difficultySelection) {
            case 0: currentDifficulty = Difficulty::EASY;   break;
            case 1: currentDifficulty = Difficulty::MEDIUM; break;
            case 2: currentDifficulty = Difficulty::HARD;   break;
        }
        tickInterval = GetCurrentTickInterval();
        ChangeState(GameState::MENU);
    }

    if (IsKeyPressed(KEY_ESCAPE)) {
        ChangeState(GameState::MENU);
    }
}

void Game::DrawDifficultySelect() {
    const Theme& theme = themeManager.GetTheme();
    background.DrawMenuBackground(screenW, screenH, theme.vortexBaseHue, theme.vortexRangeHue);

    Difficulty shown;
    switch (difficultySelection) {
        case 0: shown = Difficulty::EASY;   break;
        case 1: shown = Difficulty::MEDIUM; break;
        default: shown = Difficulty::HARD;  break;
    }
    DrawDifficultyScreen(shown, screenW, screenH, theme);
}

// =============================================================================
// SETTINGS
// =============================================================================
void Game::UpdateSettings() {
    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
        settingsSelection--;
        if (settingsSelection < 0) settingsSelection = 3;
    }
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
        settingsSelection++;
        if (settingsSelection > 3) settingsSelection = 0;
    }

    bool actionTriggered = IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_SPACE);

    // Mouse interaction
    Vector2 mousePos = GetMousePosition();
    int startY = screenH * 0.35f;
    int spacing = 80;
    int bgW = 500;
    int bgX = (screenW - bgW) / 2;
    
    for (int i = 0; i < 4; i++) {
        Rectangle btnRec = { (float)bgX, (float)(startY + i * spacing - 25), (float)bgW, 50.0f };
        if (CheckCollisionPointRec(mousePos, btnRec)) {
            settingsSelection = i;
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                actionTriggered = true;
            }
        }
    }

    // Corner back button logic
    Rectangle cornerBackRec = { 20.0f, 20.0f, 100.0f, 40.0f };
    if (CheckCollisionPointRec(mousePos, cornerBackRec) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        ChangeState(GameState::MENU);
    }

    if (actionTriggered) {
        switch (settingsSelection) {
            case 0: themeManager.NextTheme();   break;
            case 1: obstacles.SetEnabled(!obstacles.IsEnabled()); break;
            case 2: audioManager.ToggleMusic(); break;
            case 3: ChangeState(GameState::MENU); break;
        }
    }

    if (IsKeyPressed(KEY_ESCAPE)) {
        ChangeState(GameState::MENU);
    }
}

void Game::DrawSettings() {
    const Theme& theme = themeManager.GetTheme();
    background.DrawMenuBackground(screenW, screenH, theme.vortexBaseHue, theme.vortexRangeHue);

    DrawSettingsScreen(theme, themeManager.GetThemeName(), obstacles.IsEnabled(), audioManager.IsMusicPlaying(), screenW, screenH);
    
    // Draw the selection indicator on top of the settings text
    int startY = screenH * 0.35f;
    int spacing = 80;
    
    // Draw Glassmorphic selection highlight behind the text
    int bgW = 500;
    int bgX = (screenW - bgW) / 2;
    DrawRectangleRounded({(float)bgX, (float)(startY + settingsSelection * spacing - 25),
                          (float)bgW, 50.0f}, 0.2f, 6,
                         {theme.accent.r, theme.accent.g, theme.accent.b, 30});
    
    // Draw animated border around selection
    float hue = fmodf((float)GetTime() * BUTTON_GLOW_SPEED * 50.0f, 360.0f);
    // Rough HSL to RGB approximation since we can't easily call the static UI function here
    // We'll just use the accent color with a pulsing alpha for the border
    float pulse = (float)sin(GetTime() * 4.0) * 0.5f + 0.5f;
    Color borderCol = {theme.accent.r, theme.accent.g, theme.accent.b, (unsigned char)(100 + 155 * pulse)};
    DrawRectangleRoundedLines({(float)bgX, (float)(startY + settingsSelection * spacing - 25),
                               (float)bgW, 50.0f}, 0.2f, 6, 2.0f, borderCol);
                               
    // Draw corner back button
    Rectangle cornerBackRec = { 20.0f, 20.0f, 100.0f, 40.0f };
    bool cornerHover = CheckCollisionPointRec(GetMousePosition(), cornerBackRec);
    DrawModernButton("Back", 20.0f, 20.0f, 100.0f, 40.0f, cornerHover, (float)GetTime(), theme);
}

// =============================================================================
// LOADING SCREEN
// =============================================================================
void Game::UpdateLoading() {
    float dt = GetFrameTime();
    loadingTimer += dt;
    loadingScreen.Update(dt, screenW, screenH);
    
    // 3 seconds loading transition
    if (loadingTimer >= 3.0f) {
        StartNewGame();
        ChangeState(GameState::GAMEPLAY);
    }
}

void Game::DrawLoading() {
    // Clear screen explicitly here if we want completely dark background, 
    // but the main loop clears with theme background anyway.
    loadingScreen.Draw(screenW, screenH, themeManager.GetTheme());
}

// =============================================================================
// GAMEPLAY
// =============================================================================
void Game::UpdateGameplay() {
    float dt = GetFrameTime();

    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_P)) {
        ChangeState(GameState::PAUSED);
        return;
    }

    HandleMovementInput();
    powerUp.Update(dt, snake.GetBody(), obstacles.GetPositions(), food.GetPosition());

    moveTimer += dt;
    float currentTick = GetCurrentTickInterval();

    if (moveTimer >= currentTick) {
        moveTimer = 0.0f;
        snake.Update();
        CheckCollisions();
    }

    gameTime += dt;

    // --- Score Animation Logic (Subway Surfers style) ---
    float actualScore = (float)scoreManager.GetCurrentScore();
    if (displayedScore < actualScore) {
        // Smooth lerp towards actual score
        displayedScore += (actualScore - displayedScore) * dt * SCORE_LERP_SPEED;
        // Snap if close
        if (actualScore - displayedScore < 0.5f) {
            displayedScore = actualScore;
        }
    }
    
    // Decrease pop timer
    if (scorePopTimer > 0.0f) {
        scorePopTimer -= dt;
        if (scorePopTimer < 0.0f) scorePopTimer = 0.0f;
    }
}

void Game::DrawGameplay() {
    const Theme& theme = themeManager.GetTheme();

    background.Draw(screenW, screenH, theme.vortexBaseHue, theme.vortexRangeHue);
    DrawPlayArea(screenW, screenH, cellSize, gridOffsetX, gridOffsetY, theme);
    obstacles.Draw(theme.obstacle, cellSize, gridOffsetX, gridOffsetY);
    food.Draw(theme.food, cellSize, gridOffsetX, gridOffsetY);
    powerUp.Draw(cellSize, gridOffsetX, gridOffsetY);
    snake.Draw(theme.snakeHead, theme.snakeBody, cellSize, gridOffsetX, gridOffsetY);
    
    DrawModernHUD(displayedScore, scoreManager.GetHighScore(), scorePopTimer,
                  currentDifficulty, screenW, theme);

    // Power-up HUD positioning
    powerUp.DrawEffectHUD(screenW - 200, 70, screenW);

    DrawText(TextFormat("Length: %d", snake.GetLength()),
             25, 70, 18, theme.textSecondary);
}

// =============================================================================
// PAUSED
// =============================================================================
void Game::UpdatePaused() {
    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_P)) {
        ChangeState(GameState::GAMEPLAY);
    }
}

void Game::DrawPaused() {
    const Theme& theme = themeManager.GetTheme();
    DrawGameplay();
    DrawPauseOverlay(screenW, screenH, theme);
}

// =============================================================================
// GAME OVER
// =============================================================================
void Game::UpdateGameOver() {
    if (newHighScore) {
        for (int key = KEY_A; key <= KEY_Z; key++) {
            if (IsKeyPressed(key) && (int)playerInitials.length() < MAX_INITIALS_LENGTH) {
                playerInitials += (char)key;
            }
        }
        if (IsKeyPressed(KEY_BACKSPACE) && !playerInitials.empty()) {
            playerInitials.pop_back();
        }
        if (IsKeyPressed(KEY_ENTER) && !playerInitials.empty()) {
            while ((int)playerInitials.length() < MAX_INITIALS_LENGTH) {
                playerInitials += ' ';
            }
            scoreManager.InsertScore(playerInitials, scoreManager.GetCurrentScore());
            newHighScore = false;
            ChangeState(GameState::LEADERBOARD);
            return;
        }
    } else {
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_ESCAPE)) {
            ChangeState(GameState::MENU);
            return;
        }
    }

    if (IsKeyPressed(KEY_R)) {
        if (newHighScore && !playerInitials.empty()) {
            while ((int)playerInitials.length() < MAX_INITIALS_LENGTH) {
                playerInitials += ' ';
            }
            scoreManager.InsertScore(playerInitials, scoreManager.GetCurrentScore());
        }
        StartNewGame();
        ChangeState(GameState::GAMEPLAY);
    }
}

void Game::DrawGameOver() {
    const Theme& theme = themeManager.GetTheme();
    background.DrawMenuBackground(screenW, screenH, theme.vortexBaseHue, theme.vortexRangeHue);
    DrawGameOverScreen(scoreManager.GetCurrentScore(), newHighScore, playerInitials, screenW, screenH, theme);
}

// =============================================================================
// LEADERBOARD
// =============================================================================
void Game::UpdateLeaderboard() {
    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER)) {
        ChangeState(GameState::MENU);
    }
}

void Game::DrawLeaderboard() {
    const Theme& theme = themeManager.GetTheme();
    background.DrawMenuBackground(screenW, screenH, theme.vortexBaseHue, theme.vortexRangeHue);
    DrawLeaderboardScreen(scoreManager.GetLeaderboard(), screenW, screenH, theme);
}

// =============================================================================
// StartNewGame
// =============================================================================
void Game::StartNewGame() {
    snake.Reset();
    scoreManager.ResetCurrentScore();
    powerUp.Reset();
    moveTimer = 0.0f;
    gameTime = 0.0f;
    displayedScore = 0.0f;
    scorePopTimer = 0.0f;
    playerInitials = "";
    newHighScore = false;

    tickInterval = GetCurrentTickInterval();
    obstacles.Clear();
    obstacles.Generate(currentDifficulty, snake.GetBody());
    food.Spawn(snake.GetBody(), obstacles.GetPositions());
}

float Game::GetCurrentTickInterval() const {
    float interval = MEDIUM_TICK_INTERVAL;
    switch (currentDifficulty) {
        case Difficulty::EASY:   interval = EASY_TICK_INTERVAL;   break;
        case Difficulty::MEDIUM: interval = MEDIUM_TICK_INTERVAL; break;
        case Difficulty::HARD:   interval = HARD_TICK_INTERVAL;   break;
    }
    if (powerUp.IsSpeedBoostActive()) {
        interval *= SPEED_BOOST_MULTIPLIER;
    }
    return interval;
}

void Game::HandleMovementInput() {
    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) {
        snake.SetDirection({1, 0});
    }
    if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) {
        snake.SetDirection({-1, 0});
    }
    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
        snake.SetDirection({0, -1});
    }
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
        snake.SetDirection({0, 1});
    }
}

void Game::CheckCollisions() {
    Vector2 head = snake.GetHeadPosition();
    bool gameOver = false;

    if (snake.CheckWallCollision()) gameOver = true;
    if (snake.CheckSelfCollision()) gameOver = true;
    if (obstacles.CheckCollision(head)) gameOver = true;

    if (gameOver) {
        audioManager.PlayGameOverSound();
        newHighScore = scoreManager.IsHighScore(scoreManager.GetCurrentScore());
        ChangeState(GameState::GAME_OVER);
        return;
    }

    Vector2 foodPos = food.GetPosition();
    if (head.x == foodPos.x && head.y == foodPos.y) {
        snake.Grow();

        int points = FOOD_SCORE;
        if (powerUp.IsScoreMultiplierActive()) {
            points *= SCORE_MULTIPLIER_VAL;
        }
        scoreManager.AddScore(points);
        
        // Trigger score animation pop
        scorePopTimer = SCORE_POP_DURATION;

        food.Spawn(snake.GetBody(), obstacles.GetPositions());
        audioManager.PlayEatSound();
    }

    if (powerUp.CheckCollision(head)) {
        audioManager.PlayPowerUpSound();
        if (powerUp.GetActiveType() == PowerUpType::SHRINK) {
            snake.Shrink(SHRINK_AMOUNT);
        }
    }
}

void Game::ChangeState(GameState newState) {
    currentState = newState;
    fadeAlpha = 0.4f;
    if (newState == GameState::MENU) {
        menuSelection = 0;
    }
}
