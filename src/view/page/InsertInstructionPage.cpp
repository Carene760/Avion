#include "view/page/InsertInstructionPage.h"
#include "imgui/imgui.h"
#include "repository/InstructionRepository.h"
#include "model/Instruction.h"
#include "utils/Utils.h"
#include <iostream>



InsertInstructionPage::InsertInstructionPage(std::vector<Instruction *>& listInst) 
    : listInst(listInst)  {}


void InsertInstructionPage::render() {

    static char time[64] = "";
    static char gammaX[64] = "";
    static char gammaY[64] = "";

    ImGui::InputText("Time", time, IM_ARRAYSIZE(time));
    ImGui::InputText("Gamma_X", gammaX, IM_ARRAYSIZE(gammaX));
    ImGui::InputText("Gamma_Y", gammaY, IM_ARRAYSIZE(gammaY));

    if (ImGui::Button("Insert Instruction")) {

        Instruction* in = new Instruction();
        std::string strGammaX(gammaX);
        if (strGammaX == " " || strGammaX == "") {
            in->setGammaX(std::nullopt);
        } else {
            in->setGammaX(std::stof(strGammaX));
        }

        std::string strGammaY(gammaY);
        if (strGammaY == " " || strGammaY == "") {
            in->setGammaY(std::nullopt);
        } else {
            in->setGammaY(std::stof(strGammaY));
        }

        in->setTime(Utils::fromHour(time));

        // std::cout << in->getTime() << " " 
        //           << (in->getGammaX().has_value() ? std::to_string(in->getGammaX().value()) : "null") << " " 
        //           << (in->getGammaY().has_value() ? std::to_string(in->getGammaY().value()) : "null") << std::endl;

        InstructionRepository::save(*in, "data/instructions.txt");
        listInst.push_back(in);
    }
}