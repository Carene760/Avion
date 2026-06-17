#pragma once

#include "view/page/Page.h"
#include "model/Avion.h"
#include "imgui/imgui.h"

// VIEW (ImGui part): The main flight page — shows a HUD with live plane data.
// It only READS from the model, never modifies it.

class VolPage : public Page {
private:
    Avion* avion; // The model to read data from

public:
    VolPage(Avion* avion);

    // Renders the ImGui HUD (speeds, altitude, distance...)
    void render() override;
};