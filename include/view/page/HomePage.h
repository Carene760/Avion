#pragma once
#include "view/page/Page.h"
#include <vector>
#include "model/Avion.h"
#include "model/Piste.h"
#include "model/GameState.h"

class HomePage : public Page {
private:
    GameState* gameState;
    std::vector<Avion*>& avions;
    std::vector<Piste*>& pistes;
    Avion*& selectedAvion;
    Piste*& selectedPiste;
    int currentAvionIdx;
    int currentPisteIdx;
public:
    HomePage(GameState* gs, std::vector<Avion*>& a, std::vector<Piste*>& p, Avion*& selA, Piste*& selP);
    void render() override;
};
