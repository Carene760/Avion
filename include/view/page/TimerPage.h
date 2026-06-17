#pragma once

#include "view/page/Page.h"
#include "model/GameState.h"
#include "model/Avion.h"
#include "imgui/imgui.h"

// VIEW (ImGui): Shows the timer (hh:mm:ss:ms) and a Pause/Resume button.
// Clicking the button toggles the pause state in GameState.

class TimerPage : public Page {
private:
    GameState* gameState;
    Avion* avion;

public:
    TimerPage(GameState* gameState);
    void setAvion(Avion* avion);
    void render() override;
};
