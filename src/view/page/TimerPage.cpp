#include "view/page/TimerPage.h"

TimerPage::TimerPage(GameState* gameState)
    : gameState(gameState), avion(nullptr)
{
}

void TimerPage::setAvion(Avion* a)
{
    this->avion = a;
}

void TimerPage::render()
{
    // --- Convert elapsed seconds to hh:mm:ss:ms ---
    float elapsed   = gameState->getElapsed();
    int totalMs     = (int)(elapsed * 1000.0f);
    int ms          = totalMs % 1000;
    int totalSec    = totalMs / 1000;
    int ss          = totalSec % 60;
    int totalMin    = totalSec / 60;
    int mm          = totalMin % 60;
    int hh          = totalMin / 60;

    // Display the timer
    ImGui::Text("%02d:%02d:%02d:%03d", hh, mm, ss, ms);

    ImGui::Spacing();

    // Pause / Resume button
    const char* label = gameState->isPaused() ? "Resume" : "Pause";
    if (ImGui::Button(label, ImVec2(-1, 0))) {
        gameState->togglePause();
    }
}
