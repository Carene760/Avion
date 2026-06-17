#include "repository/InstructionRepository.h"
#include "model/Instruction.h"
#include "utils/Utils.h"
#include <string>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>


std::vector<Instruction*> InstructionRepository::loadInstruction(const std::string& filepath) {

    std::vector<Instruction*> list;
    std::ifstream file(filepath);
    if (!file.is_open()) return list;

    std::string line;
    while (std::getline(file, line)) {
        
        std::vector<std::string> instructions = Utils::split(line, ';');

        for(int i=0; i<instructions.size(); i++){
            std::vector<std::string> single = Utils::split(instructions[i], ',');
            Instruction* in = new Instruction();

            in->setTime(Utils::fromHour(single[0]));

            if (single[1] == "" || single[1] == " " ) {
                in->setGammaX(std::nullopt);
            } else {
                in->setGammaX(std::stof(single[1]));
            }

            if (single[2] == "" || single[2] == " " ) {
                in->setGammaY(std::nullopt);
            } else {
                in->setGammaY(std::stof(single[2]));
            }

            list.push_back(in);
        }
    }

    return list;
}

void InstructionRepository::save(const Instruction& instruction, const std::string& filepath) {
    std::ofstream file(filepath, std::ios::app);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file to save: " + filepath);
    }

    std::string gammaX = " ";
    std::string gammaY = " ";
    std::string time = Utils::toHour(instruction.getTime());

    if (instruction.getGammaX().has_value()) gammaX = std::to_string(instruction.getGammaX().value());
    if (instruction.getGammaY().has_value()) gammaY = std::to_string(instruction.getGammaY().value());

    file << time << "," << gammaX << "," << gammaY << ";";
}
