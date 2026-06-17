#include "view/page/InsertAvionPage.h"
#include "imgui/imgui.h"
#include "repository/AvionRepository.h"

InsertAvionPage::InsertAvionPage(std::vector<Avion*>& a) 
    : avions(a), bufferNom(""), vx(0.0f), vy(0.0f), alt(0.0f), 
      dist(0.0f), dec(0.0f), gx(0.0f), gy(0.0f), 
      gxmin(0.0f), gymin(0.0f) {}

void InsertAvionPage::render() {
    ImGui::InputText("Nom", bufferNom, IM_ARRAYSIZE(bufferNom));
    ImGui::InputFloat("Vit X", &vx);
    ImGui::InputFloat("Vit Y", &vy);
    ImGui::InputFloat("Altitude", &alt);
    ImGui::InputFloat("Dist Piste", &dist);
    ImGui::InputFloat("V Decrochage", &dec);
    ImGui::InputFloat("Accel X", &gx);
    ImGui::InputFloat("Accel Y", &gy);
    ImGui::InputFloat("Accel X Min", &gxmin);
    ImGui::InputFloat("Accel Y Min", &gymin);

    if (ImGui::Button("Insert Avion")) {
        Avion* av = new Avion();
        av->setNom(bufferNom);
        av->setVx(vx);
        av->setVy(vy);
        av->setAltitude(alt);
        av->setDistancePiste(dist);
        av->setVDecrochage(dec);
        av->setAccelerationX(gx);
        av->setAccelerationY(gy);
        av->setAccelerationXMin(gxmin);
        av->setAccelerationYMin(gymin);
        
        AvionRepository::save(*av, "data/avion.txt");
        avions.push_back(av);
        
        bufferNom[0] = '\0'; // Clear the name
    }
}
