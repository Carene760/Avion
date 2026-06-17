#pragma once

#include <SFML/Graphics.hpp>
#include "model/Avion.h"
#include "model/Piste.h"
#include "view/object/PisteRender.h"

// VIEW (SFML part): Draws the plane and world on the SFML window.
// It reads data from the model — never modifies it.

class AvionRender {
private:
    sf::RenderWindow& window;
    Avion* avion;
    PisteRender* pisteRender;

public:
    AvionRender(sf::RenderWindow& window, Avion* avion, PisteRender* pisteRender);

    // Call this every frame after clearing the window to draw everything.
    void render();
};