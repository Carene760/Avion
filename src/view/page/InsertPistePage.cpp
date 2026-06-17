#include "view/page/InsertPistePage.h"
#include "imgui/imgui.h"
#include "repository/PisteRepository.h"

InsertPistePage::InsertPistePage(std::vector<Piste*>& p) 
    : pistes(p), bufferNom(""), longueur(0.0f) {}

void InsertPistePage::render() {
    ImGui::InputText("Nom", bufferNom, IM_ARRAYSIZE(bufferNom));
    ImGui::InputFloat("Longueur", &longueur);
    if (ImGui::Button("Insert Piste")) {
        Piste* pt = new Piste(bufferNom, longueur);
        PisteRepository::save(*pt, "data/piste.txt");
        pistes.push_back(pt);
        bufferNom[0] = '\0'; // Clear
    }
}