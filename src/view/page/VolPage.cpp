#include "view/page/VolPage.h"

VolPage::VolPage(Avion* avion)
    : avion(avion)
{
}

void VolPage::render()
{
    // ---- STALL WARNING ---- shown at the top if active
    if (avion->getEnDecrochage()) {
        // Use red color for the warning text
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.2f, 0.2f, 1.0f));
        ImGui::Separator();
        ImGui::Text("!!! DECROCHAGE !!!");
        ImGui::Text("L'avion est en chute libre !");
        ImGui::Spacing();
        ImGui::PopStyleColor();
    } else if (avion->getEnCoulee()) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.2f, 0.5f, 1.0f, 1.0f)); // Blue color for water
        ImGui::Separator();
        ImGui::Text("!!! COULEE !!!");
        ImGui::Text("L'avion s'est abime en mer !");
        ImGui::Spacing();
        ImGui::PopStyleColor();
    }

    // --- Flight data HUD ---
    // We just read values from the model and display them.
    ImGui::Separator();
    ImGui::Text("Tableau de bord");

    ImGui::Text("Vitesse X   : %.1f m/s",  avion->getVx());
    ImGui::Text("Vitesse Y   : %.1f m/s",  avion->getVy());
    ImGui::Text("Altitude    : %.1f m",     avion->getAltitude());
    ImGui::Text("Distance    : %.1f m",     avion->getDistancePiste());

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Text("Accelerations");
    ImGui::Text("Gamma X     : %.1f m/s²", avion->getCurrentGammaX());
    ImGui::Text("Gamma Y     : %.1f m/s²", avion->getCurrentGammaY());
    ImGui::TextDisabled("  (min X: %.1f  |  min Y: %.1f)",
        avion->getAccelerationXMin(), avion->getAccelerationYMin());

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Text("Controles");

    // When stalled, visually indicate controls are disabled
    if (avion->getEnDecrochage() || avion->getEnCoulee()) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.5f, 0.5f, 0.5f, 1.0f));
        ImGui::Text("(Controles desactives)");
        ImGui::PopStyleColor();
    } else {
        ImGui::TextDisabled("<- -> : ajuster vitesse X (avant/arriere)");
        ImGui::TextDisabled("^  v  : ajuster vitesse Y (monter/descendre)");
    }
}