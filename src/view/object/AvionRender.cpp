#include "view/object/AvionRender.h"

AvionRender::AvionRender(sf::RenderWindow& window, Avion* avion, PisteRender* pisteRender)
    : window(window), avion(avion), pisteRender(pisteRender)
{
}

void AvionRender::render()
{
    // ... Parallax calculation ...
    float planeScreenX = Config::PLANE_SCREEN_X;
    float planeScreenY = Config::WINDOW_HEIGHT / 2.0f;
    float alt = avion->getAltitude();
    float altitudeParallax = alt * Config::PARALLAX_FACTOR;
    float oceanSurfaceY = planeScreenY + Config::OCEAN_SURFACE_OFFSET + altitudeParallax;

    // Ocean rendering (background)
    sf::RectangleShape ocean(sf::Vector2f(Config::WINDOW_WIDTH, Config::WINDOW_HEIGHT));
    ocean.setFillColor(sf::Color(20, 100, 180));
    ocean.setPosition({0.0f, oceanSurfaceY});
    window.draw(ocean);

    // DELEGATED: Draw the runway using the new PisteRender object
    if (pisteRender) {
        pisteRender->render(oceanSurfaceY, avion->getDistancePiste());
    }

    // ------------------------------------------------------------------
    // DRAW THE PLANE
    // No rotation, no animation. During stall the altitude model value
    // drops fast (handled by controller) — the plane just visually follows it.
    // When altitude = 0, the plane sits on the ocean surface and freezes.
    // ------------------------------------------------------------------
    sf::RectangleShape plane(sf::Vector2f(Config::PLANE_WIDTH, Config::PLANE_HEIGHT));

    // If on the ground (altitude <= 0), snap plane to ocean surface
    if (alt <= 0.0f) {
        planeScreenY = oceanSurfaceY - Config::OCEAN_SURFACE_OFFSET;
    }

    plane.setFillColor(sf::Color(220, 50, 50)); // Red plane
    plane.setPosition({planeScreenX, planeScreenY});
    window.draw(plane);
}
