#pragma once

#include <SFML/Graphics.hpp>
#include "model/Avion.h"
#include "model/Piste.h"
#include "model/GameState.h"
#include <vector>
#include "repository/InstructionRepository.h"

// CONTROLLER: Handles keyboard input and updates the model.
// It does NOT draw anything — that is the View's job.

class AvionController {
private:
    Avion* avion; // Pointer to the model we control
    Piste* piste;
    GameState* gameState;

    bool uiUp = false;
    bool uiDown = false;
    bool uiLeft = false;
    bool uiRight = false;

    // Helper struct for clean key repeating
    struct KeyState {
        float timeHeld = 0.0f;
        float repeatTriggerTime = 0.0f;
    };

    KeyState keyRight;
    KeyState keyLeft;
    KeyState keyUp;
    KeyState keyDown;

    void simulateStallFall(float dt);

public:
    AvionController(Avion* avion, Piste* piste, GameState* gameState);

    // Call this once per event (fires ONCE per key press, e.g. for menus).
    void handleEvent(const sf::Event& event);

    // Accepts input from on-screen UI buttons
    void setUIInput(bool up, bool down, bool left, bool right);

    // Call this every frame for buttons that can be held down together (simultaneous input).
    void handleContinuousInput(float dt);

    // Call this every frame for continuous physics (gravity, position).
    void update(float dt);
    void processInstructions(std::vector<Instruction *> listInst, Avion* avion, GameState gameState);
};
