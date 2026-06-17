#pragma once 
#include "model/Instruction.h"
#include <vector>

class InstructionRepository {
    private:
    public:
        static std::vector<Instruction*> loadInstruction(const std::string& filepath);
        static void save(const Instruction& instruction, const std::string& filepath);
};