#include "controller/AvionController.h"
#include <SFML/Window/Keyboard.hpp>
#include "config/Config.h"
#include "imgui/imgui.h"
#include "model/Instruction.h"
#include "repository/InstructionRepository.h"
#include <vector>

#include <iostream>

AvionController::AvionController(Avion *avion, Piste *piste, GameState *gameState)
    : avion(avion), piste(piste), gameState(gameState)
{
}

// ---------------------------------------------------------------
// handleEvent — called ONCE per key press
// This is for discrete events (like pressing 'Escape' to pause).
// ---------------------------------------------------------------
void AvionController::handleEvent(const sf::Event &event)
{
    // Discrete events can be added here (e.g. if (event.key.code == sf::Keyboard::P) gameState->togglePause())
}

void AvionController::setUIInput(bool up, bool down, bool left, bool right)
{
    uiUp = up;
    uiDown = down;
    uiLeft = left;
    uiRight = right;
}

void AvionController::handleContinuousInput(float dt)
{
    // Don't process input if plane is crashed, stalled, or game is paused
    if (avion->getEnDecrochage() || avion->getEnCoulee())
        return;
    if (gameState->isPaused())
        return;

    float stepX = avion->getAccelerationX();
    float stepY = avion->getAccelerationY();
    float minX = avion->getAccelerationXMin();
    float minY = avion->getAccelerationYMin();

    float initialDelay = Config::KEY_INITIAL_DELAY;
    float repeatRate = Config::KEY_REPEAT_RATE;

    // Helper lambda to mimic OS keyboard repeat: Immediate first press, pause, then rapid repeat
    auto processKey = [&](sf::Keyboard::Key key, bool virtualHeld, KeyState &state, auto action)
    {
        // If typing in an ImGui text box, ignore physical keys, but ALWAYS allow virtual buttons
        bool isNativePressed = !ImGui::GetIO().WantCaptureKeyboard && sf::Keyboard::isKeyPressed(key);

        if (isNativePressed || virtualHeld)
        {
            if (state.timeHeld == 0.0f)
            {
                action(); // Immediate first action
                state.repeatTriggerTime = initialDelay;
            }
            state.timeHeld += dt;

            // Rapidly repeat while holding
            while (state.timeHeld >= state.repeatTriggerTime)
            {
                action();
                state.repeatTriggerTime += repeatRate;
            }
        }
        else
        {
            // Reset when key is released
            state.timeHeld = 0.0f;
            state.repeatTriggerTime = 0.0f;
        }
    };

    // 1. Horizontal Controls (X)
    processKey(sf::Keyboard::Right, uiRight, keyRight, [&]()
               { avion->setCurrentGammaX(avion->getCurrentGammaX() + stepX); });
    processKey(sf::Keyboard::Left, uiLeft, keyLeft, [&]()
               {
        float nextX = avion->getCurrentGammaX() - stepX;
        if (nextX < minX) {
            nextX = minX; // Clamp to exact minimum
        }
        avion->setCurrentGammaX(nextX); });

    // 2. Vertical Controls (Y)
    processKey(sf::Keyboard::Up, uiUp, keyUp, [&]()
               { avion->setCurrentGammaY(avion->getCurrentGammaY() + stepY); });
    processKey(sf::Keyboard::Down, uiDown, keyDown, [&]()
               {
        float nextY = avion->getCurrentGammaY() - stepY;
        if (nextY < minY) {
            nextY = minY; // Clamp to exact minimum
        }
        avion->setCurrentGammaY(nextY); });
}

// ---------------------------------------------------------------
// update — called every frame (continuous physics)
// ---------------------------------------------------------------
void AvionController::update(float dt)
{

    // ---- PROCESS INPUT ----
    handleContinuousInput(dt);

    // ---- CHECK FOR STALL ----
    if (!avion->getEnDecrochage() && !avion->getEnCoulee() &&
        avion->getVx() < avion->getVDecrochage() &&
        avion->getAltitude() > 0.0f)
    {
        avion->setEnDecrochage(true);
    }

    // ---- IF SUNK ----
    if (avion->getEnCoulee())
    {
        return; // Skip normal physics, plane has sunk
    }

    // ---- IF STALLED: only animate the fall ----
    if (avion->getEnDecrochage())
    {
        float altitude = avion->getAltitude();
        if (altitude > 0.0f)
        {
            float newAltitude = altitude - Config::STALL_FALL_SPEED * dt;
            if (newAltitude <= 0.0f)
            {
                newAltitude = 0.0f;
                // Checking if it falls onto the runway or water
                float dPiste = avion->getDistancePiste();
                bool onRunway = (dPiste <= 0.0f && dPiste >= -piste->getLongueur());
                if (!onRunway)
                {
                    avion->setEnDecrochage(false);
                    avion->setEnCoulee(true);
                }
            }
            avion->setAltitude(newAltitude);
        }

        simulateStallFall(dt);
        return; // Skip all normal physics
    }

    // ---- NORMAL PHYSICS ----

    // Apply currentGammaX to vx (continuous acceleration)
    avion->setVx(avion->getVx() + avion->getCurrentGammaX() * dt);

    // Apply currentGammaY to vy (continuous acceleration)
    avion->setVy(avion->getVy() + avion->getCurrentGammaY() * dt);

    // Distance to runway shrinks as the plane moves forward
    avion->setDistancePiste(avion->getDistancePiste() - avion->getVx() * dt);

    // Altitude changes based on vertical speed
    float newAltitude = avion->getAltitude() + avion->getVy() * dt;

    // Ground: can't go below 0
    if (newAltitude <= 0.0f)
    {
        newAltitude = 0.0f;
        if (avion->getVy() < 0.0f)
            avion->setVy(0.0f); // Stop downward motion when touching ground

        float dPiste = avion->getDistancePiste();
        bool onRunway = (dPiste <= 0.0f && dPiste >= -piste->getLongueur());
        if (!onRunway)
        {
            avion->setEnCoulee(true);
        }
    }

    avion->setAltitude(newAltitude);
}

void AvionController::processInstructions(std::vector<Instruction *> listInst, Avion *avion, GameState gameState)
{

    float previousTime = gameState.getPreviousElapsed();
    float currentTime = gameState.getElapsed();

    // std::vector<Instruction *> listInst = InstructionRepository::loadInstruction("data/instructions.txt");

    for (int i = 0; i < listInst.size(); i++)
    {
        Instruction *ins = listInst[i];

        float trigger = ins->getTime();

        // std::cout << ins->getTime() << " prev: " << previousTime << " cur: " << currentTime << " end. " << ins->getGammaX() << " " << ins->getGammaY() << std::endl;

        if (previousTime < trigger &&
            currentTime >= trigger)
        {

            if (ins->getGammaX().has_value())
            {
                avion->setCurrentGammaX(ins->getGammaX().value());
            }

            if (ins->getGammaY().has_value())
            {
                avion->setCurrentGammaY(ins->getGammaY().value());
            }

            // std::cout << " touched !";
        }
    }
}

// ---------------------------------------------------------------
// simulateStallFall
// Specialized "animation" for when the plane loses control.
// ---------------------------------------------------------------
void AvionController::simulateStallFall(float dt)
{
    float altitude = avion->getAltitude();
    if (altitude > 0.0f)
    {
        float newAltitude = altitude - Config::STALL_FALL_SPEED * dt;
        if (newAltitude < 0.0f)
            newAltitude = 0.0f;
        avion->setAltitude(newAltitude);
    }
}
