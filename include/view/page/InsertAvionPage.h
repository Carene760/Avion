#pragma once
#include "view/page/Page.h"
#include <vector>
#include "model/Avion.h"

class InsertAvionPage : public Page {
private:
    std::vector<Avion*>& avions;
    char bufferNom[128];
    float vx, vy, alt, dist, dec, gx, gy, gxmin, gymin;
public:
    InsertAvionPage(std::vector<Avion*>& a);
    void render() override;
};
