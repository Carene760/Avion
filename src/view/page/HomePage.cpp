#include "view/page/HomePage.h"
#include "imgui/imgui.h"

HomePage::HomePage(GameState* gs, std::vector<Avion*>& a, std::vector<Piste*>& p, Avion*& selA, Piste*& selP)
    : gameState(gs), avions(a), pistes(p), selectedAvion(selA), selectedPiste(selP), currentAvionIdx(0), currentPisteIdx(0) {}

void HomePage::render() {
    if (!avions.empty()) {
        if (currentAvionIdx >= avions.size()) currentAvionIdx = 0;
        const char* currentAvionName = avions[currentAvionIdx]->getNom().c_str();
        if (ImGui::BeginCombo("Select Avion", currentAvionName)) {
            for (int n = 0; n < avions.size(); n++) {
                bool is_selected = (currentAvionIdx == n);
                if (ImGui::Selectable(avions[n]->getNom().c_str(), is_selected)) {
                    currentAvionIdx = n;
                }
                if (is_selected) ImGui::SetItemDefaultFocus();
            }
            ImGui::EndCombo();
        }
    } else {
        ImGui::Text("No airplanes available.");
    }

    if (!pistes.empty()) {
        if (currentPisteIdx >= pistes.size()) currentPisteIdx = 0;
        const char* currentPisteName = pistes[currentPisteIdx]->getNom().c_str();
        if (ImGui::BeginCombo("Select Piste", currentPisteName)) {
            for (int n = 0; n < pistes.size(); n++) {
                bool is_selected = (currentPisteIdx == n);
                if (ImGui::Selectable(pistes[n]->getNom().c_str(), is_selected)) {
                    currentPisteIdx = n;
                }
                if (is_selected) ImGui::SetItemDefaultFocus();
            }
            ImGui::EndCombo();
        }
    } else {
        ImGui::Text("No runways available.");
    }

    ImGui::Spacing();
    if (ImGui::Button("Lancer", ImVec2(120, 40))) {
        if (!avions.empty() && !pistes.empty()) {
            selectedAvion = avions[currentAvionIdx];
            selectedPiste = pistes[currentPisteIdx];
            gameState->setGameStarted(true);
        }
    }
}
