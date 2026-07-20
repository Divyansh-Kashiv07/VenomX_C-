// =============================================================================
// ScoreManager.cpp — Score tracking and leaderboard file I/O
// =============================================================================
// LEADERBOARD FILE FORMAT (scores.txt):
//   Each line contains player initials and score, separated by a space:
//     AAA 15000
//     BOB 12300
//     CAT 9800
//   Lines are sorted by score (highest first). Maximum 10 entries.
//
// WHY plain text instead of binary?
//   - Human readable — you can open it in Notepad to check/debug
//   - Easy to parse with >> operator
//   - Cross-platform (no endianness issues)
//   - Good enough for 10 entries (binary would be overkill)
// =============================================================================

#include "ScoreManager.h"
#include "Constants.h"
#include <fstream>     // For file reading (ifstream) and writing (ofstream)
#include <algorithm>   // For std::sort
#include <iostream>    // For error messages (debugging)

// =============================================================================
// Constructor — Load existing scores from file
// =============================================================================
ScoreManager::ScoreManager() : currentScore(0) {
    LoadScores();
}

// =============================================================================
// Score manipulation
// =============================================================================
void ScoreManager::AddScore(int points) {
    currentScore += points;
}

void ScoreManager::ResetCurrentScore() {
    currentScore = 0;
}

int ScoreManager::GetCurrentScore() const {
    return currentScore;
}

int ScoreManager::GetHighScore() const {
    if (leaderboard.empty()) return 0;
    return leaderboard[0].score;  // First entry is the highest (sorted)
}

// =============================================================================
// IsHighScore — Would this score make it into the top 10?
// =============================================================================
bool ScoreManager::IsHighScore(int score) const {
    if (score <= 0) return false;

    // If we have fewer than 10 entries, any positive score qualifies
    if ((int)leaderboard.size() < MAX_LEADERBOARD) return true;

    // Otherwise, beat the lowest score in the top 10
    return score > leaderboard.back().score;
}

// =============================================================================
// InsertScore — Add a new entry and maintain sorted order
// =============================================================================
// HOW IT WORKS:
//   1. Add the new entry to the list
//   2. Sort the list by score (highest first)
//   3. If more than 10 entries, remove the lowest
//   4. Save to file
void ScoreManager::InsertScore(const std::string& initials, int score) {
    leaderboard.push_back(ScoreEntry(initials, score));

    // Sort by score in DESCENDING order (highest first)
    // The lambda function tells sort() how to compare two entries:
    //   "a goes before b if a's score is GREATER than b's score"
    std::sort(leaderboard.begin(), leaderboard.end(),
              [](const ScoreEntry& a, const ScoreEntry& b) {
                  return a.score > b.score;
              });

    // Keep only the top 10
    if ((int)leaderboard.size() > MAX_LEADERBOARD) {
        leaderboard.resize(MAX_LEADERBOARD);
    }

    // Save to file immediately so scores persist even if the game crashes
    SaveScores();
}

const std::vector<ScoreEntry>& ScoreManager::GetLeaderboard() const {
    return leaderboard;
}

// =============================================================================
// LoadScores — Read leaderboard from file
// =============================================================================
// Uses ifstream (input file stream) to read text line by line.
// The >> operator reads whitespace-separated tokens automatically:
//   "AAA 15000" → initials = "AAA", score = 15000
void ScoreManager::LoadScores() {
    leaderboard.clear();

    // Open the file for reading
    std::ifstream file(SCORES_FILE);

    // If the file doesn't exist yet, that's fine — start with empty leaderboard
    if (!file.is_open()) return;

    std::string initials;
    int score;

    // Read entries until end of file
    // The >> operator skips whitespace and reads the next token
    while (file >> initials >> score) {
        leaderboard.push_back(ScoreEntry(initials, score));
    }

    file.close();

    // Sort just in case the file was manually edited out of order
    std::sort(leaderboard.begin(), leaderboard.end(),
              [](const ScoreEntry& a, const ScoreEntry& b) {
                  return a.score > b.score;
              });

    // Trim to max entries
    if ((int)leaderboard.size() > MAX_LEADERBOARD) {
        leaderboard.resize(MAX_LEADERBOARD);
    }
}

// =============================================================================
// SaveScores — Write leaderboard to file
// =============================================================================
// Uses ofstream (output file stream) to write text.
// We write each entry on its own line in "INITIALS SCORE" format.
void ScoreManager::SaveScores() {
    // Open file for writing (creates it if it doesn't exist, overwrites if it does)
    std::ofstream file(SCORES_FILE);

    if (!file.is_open()) {
        // If we can't open the file (e.g. read-only folder), just skip saving.
        // The game still works — scores just won't persist after closing.
        return;
    }

    for (const auto& entry : leaderboard) {
        file << entry.initials << " " << entry.score << "\n";
    }

    file.close();
}
