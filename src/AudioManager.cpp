// =============================================================================
// AudioManager.cpp — Sound effects and music implementation
// =============================================================================
// GRACEFUL FALLBACK STRATEGY:
//   Every Load function checks if the file exists with FileExists() (raylib).
//   If the file is missing, we set a "loaded" flag to false and skip all
//   future play attempts for that sound. This means the game NEVER crashes
//   because of missing audio files — it just plays in silence.
//
// WHERE TO GET SOUND FILES:
//   Place .wav or .mp3 files in assets/sounds/ with these exact names:
//     eat.wav      — Short "chomp" or "ding" sound
//     gameover.wav — Dramatic or sad sound effect
//     powerup.wav  — Shimmery/magical pickup sound
//     music.mp3    — Looping background track (any royalty-free music)
//
//   Free sources: freesound.org, pixabay.com/music, opengameart.org
// =============================================================================

#include "AudioManager.h"
#include "Constants.h"

// =============================================================================
// Constructor — Initialize all flags to safe defaults
// =============================================================================
AudioManager::AudioManager()
    : eatLoaded(false)
    , gameOverLoaded(false)
    , powerUpLoaded(false)
    , musicLoaded(false)
    , musicEnabled(false)
    , initialized(false)
{
}

// =============================================================================
// Destructor — Clean up (calls Shutdown if not already called)
// =============================================================================
AudioManager::~AudioManager() {
    if (initialized) {
        Shutdown();
    }
}

// =============================================================================
// Init — Initialize audio device and load sounds
// =============================================================================
void AudioManager::Init() {
    // Initialize raylib's audio subsystem
    InitAudioDevice();
    initialized = true;

    // Try to load each sound file — check if file exists first
    // FileExists() is a raylib function that returns true if the file is on disk

    if (FileExists(SFX_EAT)) {
        eatSound = LoadSound(SFX_EAT);
        eatLoaded = true;
    }

    if (FileExists(SFX_GAMEOVER)) {
        gameOverSound = LoadSound(SFX_GAMEOVER);
        gameOverLoaded = true;
    }

    if (FileExists(SFX_POWERUP)) {
        powerUpSound = LoadSound(SFX_POWERUP);
        powerUpLoaded = true;
    }

    if (FileExists(MUSIC_BG)) {
        bgMusic = LoadMusicStream(MUSIC_BG);
        bgMusic.looping = true;  // Music loops forever
        musicLoaded = true;
    }
}

// =============================================================================
// Shutdown — Unload all sounds and close audio device
// =============================================================================
// CONCEPT: Resource cleanup (RAII)
//   Every resource we loaded MUST be unloaded to prevent memory leaks.
//   This is a fundamental principle: "clean up after yourself!"
void AudioManager::Shutdown() {
    if (!initialized) return;

    if (eatLoaded)       UnloadSound(eatSound);
    if (gameOverLoaded)  UnloadSound(gameOverSound);
    if (powerUpLoaded)   UnloadSound(powerUpSound);
    if (musicLoaded) {
        StopMusicStream(bgMusic);
        UnloadMusicStream(bgMusic);
    }

    CloseAudioDevice();
    initialized = false;
}

// =============================================================================
// Play functions — Each checks the "loaded" flag before playing
// =============================================================================
void AudioManager::PlayEatSound() {
    if (eatLoaded) PlaySound(eatSound);
}

void AudioManager::PlayGameOverSound() {
    if (gameOverLoaded) PlaySound(gameOverSound);
}

void AudioManager::PlayPowerUpSound() {
    if (powerUpLoaded) PlaySound(powerUpSound);
}

// =============================================================================
// Music controls
// =============================================================================
void AudioManager::ToggleMusic() {
    if (!musicLoaded) return;  // Can't toggle if music file wasn't loaded

    musicEnabled = !musicEnabled;

    if (musicEnabled) {
        PlayMusicStream(bgMusic);
    } else {
        StopMusicStream(bgMusic);
    }
}

// UpdateMusic MUST be called every frame for streaming to work
// raylib streams music in chunks — without this call, playback stutters
void AudioManager::UpdateMusic() {
    if (musicLoaded && musicEnabled) {
        UpdateMusicStream(bgMusic);
    }
}

bool AudioManager::IsMusicPlaying() const {
    return musicEnabled;
}
