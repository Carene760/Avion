#pragma once
#include "view/page/Page.h"
#include <vector>
#include "model/Piste.h"

class InsertPistePage : public Page {
private:
    std::vector<Piste*>& pistes;
    char bufferNom[128];
    float longueur;
public:
    InsertPistePage(std::vector<Piste*>& p);
    void render() override;
};
