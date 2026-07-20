// =============================================================================
// main.cpp — Program entry point
// =============================================================================
// This is where the program starts. It's intentionally tiny — all the real
// work happens inside the Game class. This follows the "thin main" pattern:
// main() should only create objects and start the program, not contain logic.
//
// CONCEPT: Separation of concerns
//   main() creates the Game object and calls Run(). The Game class handles
//   everything else. This makes the code organized and testable.
// =============================================================================

#include "Game.h"   // Our main Game class

int main() {
    // Create the game object — this sets up the window, loads resources, etc.
    Game game;

    // Start the game loop — this function runs until the player closes the window
    game.Run();

    // When Run() returns, the game is over. The Game destructor cleans up
    // all resources (window, audio, etc.) automatically.
    return 0;
}
