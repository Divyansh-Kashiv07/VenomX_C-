// =============================================================================
// ScoreManager.h — High score tracking and file persistence
// =============================================================================
// Tracks the current game score and persists a top-10 leaderboard to a file.
// The file format is simple plain text — one entry per line:
//   AAA 12345
//   BOB 9800
//   ...
// This makes it human-readable and easy to debug.
//
// CONCEPT: File I/O (exam topic!)
//   We use C++ file streams (ifstream for reading, ofstream for writing).
//   The leaderboard is loaded when the game starts and saved whenever a
//   new high score is added. We keep the list sorted by score (highest first).
//
// CONCEPT: Structs
//   ScoreEntry is a simple struct that groups related data (initials + score)
//   into a single unit. This is cleaner than using two separate arrays.
// =============================================================================

#pragma once

#include <string>
#include <vector>

// A single leaderboard entry — player's initials and their score
struct ScoreEntry {
    std::string initials;  // 3 characters, e.g. "AAA", "VXC"
    int score;             // The player's final score

    // Constructor for convenience
    ScoreEntry(const std::string& init = "---", int s = 0)
        : initials(init), score(s) {}
};

class ScoreManager {
public:
    // -------------------------------------------------------------------------
    // Constructor — Loads existing scores from file (if any)
    // -------------------------------------------------------------------------
    ScoreManager();

    // -------------------------------------------------------------------------
    // Score manipulation during gameplay
    // -------------------------------------------------------------------------
    void AddScore(int points);       // Add points to current score
    void ResetCurrentScore();        // Reset score to 0 (new game)
    int  GetCurrentScore() const;    // Get the current game score
    int  GetHighScore() const;       // Get the all-time high score (#1)

    // -------------------------------------------------------------------------
    // Leaderboard management
    // -------------------------------------------------------------------------
    // IsHighScore: Would the given score make it into the top 10?
    bool IsHighScore(int score) const;

    // InsertScore: Add a new entry to the leaderboard and save to file
    void InsertScore(const std::string& initials, int score);

    // GetLeaderboard: Get the full sorted leaderboard (for display)
    const std::vector<ScoreEntry>& GetLeaderboard() const;

    // -------------------------------------------------------------------------
    // File operations
    // -------------------------------------------------------------------------
    void LoadScores();    // Read scores from file into memory
    void SaveScores();    // Write scores from memory to file

private:
    int currentScore;                     // Score in the current game
    std::vector<ScoreEntry> leaderboard;  // Top 10 scores, sorted highest-first
};
