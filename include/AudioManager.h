// =============================================================================
// AudioManager.h — Sound effects and music management
// =============================================================================
// Wraps raylib's audio system to provide simple play/stop/toggle functions.
// Uses GRACEFUL FALLBACK: if sound files are missing, the game still runs
// without crashing — it just skips the audio.
//
// PLACEHOLDER SOUND FILES:
//   The student should place these files in assets/sounds/:
//     - eat.wav       — Short "chomp" sound when snake eats food
//     - gameover.wav  — Sad/dramatic sound when the game ends
//     - powerup.wav   — Shimmery/magical sound when collecting a power-up
//     - music.mp3     — Looping background music (any royalty-free track)
//
//   Recommended free sources:
//     - freesound.org
//     - pixabay.com/music
//     - opengameart.org
//
// CONCEPT: Resource management (RAII)
//   We load sounds in Init() and unload them in Shutdown(). This prevents
//   memory leaks — every resource that is loaded MUST be unloaded.
// =============================================================================

#pragma once

#include "raylib.h"

class AudioManager {
public:
    // -------------------------------------------------------------------------
    // Constructor / Destructor
    // -------------------------------------------------------------------------
    AudioManager();
    ~AudioManager();

    // -------------------------------------------------------------------------
    // Init — Initialize audio device and load sound files
    // -------------------------------------------------------------------------
    // Call this AFTER InitWindow() (raylib needs a window first for audio).
    // If a sound file is missing, the corresponding bool flag is set to false
    // and playing that sound is silently skipped.
    void Init();

    // -------------------------------------------------------------------------
    // Shutdown — Unload all sounds and close the audio device
    // -------------------------------------------------------------------------
    // Call this BEFORE CloseWindow().
    void Shutdown();

    // -------------------------------------------------------------------------
    // Play sounds — Each checks if the sound was loaded before playing
    // -------------------------------------------------------------------------
    void PlayEatSound();
    void PlayGameOverSound();
    void PlayPowerUpSound();

    // -------------------------------------------------------------------------
    // Music controls
    // -------------------------------------------------------------------------
    void ToggleMusic();           // Turn music on/off
    void UpdateMusic();           // Must be called every frame to stream music
    bool IsMusicPlaying() const;  // Is music currently on?

private:
    // Sound effects (short clips loaded fully into memory)
    Sound eatSound;
    Sound gameOverSound;
    Sound powerUpSound;

    // Background music (streamed from file, not fully loaded)
    Music bgMusic;

    // Flags: did the file load successfully?
    bool eatLoaded;
    bool gameOverLoaded;
    bool powerUpLoaded;
    bool musicLoaded;

    // Is music currently enabled by the player?
    bool musicEnabled;

    // Has Init() been called?
    bool initialized;
};
