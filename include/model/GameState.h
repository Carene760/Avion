#pragma once

// MODEL: Holds the global game state (timer + pause).
// Nothing else is allowed to track time or pause state.

class GameState {
private:
    bool  paused;         // Is the game currently paused?
    bool  gameStarted;    // Has the game started from the menu?
    float elapsedSeconds; // Total time played (pause time excluded)
    float previousElapsedSeconds;

public:
    GameState()
        : paused(false)
        , gameStarted(false)
        , elapsedSeconds(0.0f)
    {}

    // --- Getters ---
    bool  isPaused()        const { return paused; }
    bool  isGameStarted()   const { return gameStarted; }
    float getPreviousElapsed()  const {return previousElapsedSeconds; }
    float getElapsed()      const { return elapsedSeconds; }

    // --- Actions ---
    void togglePause()            { paused = !paused; }
    void setPaused(bool b)        { paused = b; }
    void setGameStarted(bool b)   { gameStarted = b; }
    
    // Call every frame with the real dt ONLY when not paused
    void addTime(float dt)        { elapsedSeconds += dt; previousElapsedSeconds =  elapsedSeconds - dt;}
};
