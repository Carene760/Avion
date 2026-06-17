#pragma once
#include "view/page/Page.h"
#include <vector>
#include "model/Piste.h"
#include "model/Instruction.h"

class InsertInstructionPage : public Page
{

private:
    std::vector<Instruction *> &listInst;

public:
    InsertInstructionPage(std::vector<Instruction *> &listInst);
    void render() override;
};
