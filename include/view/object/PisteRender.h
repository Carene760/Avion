#pragma once

#include <SFML/Graphics.hpp>
#include "model/Piste.h"
#include "config/Config.h"

// VIEW (SFML part): Draws the runway and its markings.
class PisteRender {
private:
    sf::RenderWindow& window;
    Piste* piste;

public:
    PisteRender(sf::RenderWindow& window, Piste* piste);

    /**
     * Draws the runway relative to the plane's position.
     * @param oceanSurfaceY The Y coordinate where the ground/water starts
     * @param distToPiste Horizontal distance from plane to runway start (m)
     */
    void render(float oceanSurfaceY, float distToPiste);
};
