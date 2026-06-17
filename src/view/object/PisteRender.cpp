#include "view/object/PisteRender.h"

PisteRender::PisteRender(sf::RenderWindow& window, Piste* piste)
    : window(window), piste(piste)
{
}

void PisteRender::render(float oceanSurfaceY, float distToPiste)
{
    if (!piste) return;

    // Horizontal position on screen
    // The plane is at Config::PLANE_SCREEN_X
    float runwayScreenX = Config::PLANE_SCREEN_X + distToPiste;
    float pLongueur = piste->getLongueur();

    // Optimization: only draw if it's within range of the screen
    if (runwayScreenX < Config::WINDOW_WIDTH + 200.0f && runwayScreenX + pLongueur > -200.0f) {
        // Draw the main runway body (gray rectangle)
        sf::RectangleShape runway(sf::Vector2f(pLongueur, Config::RUNWAY_HEIGHT));
        runway.setFillColor(sf::Color(100, 100, 100)); // Asphalt gray
        runway.setPosition({runwayScreenX, oceanSurfaceY});
        window.draw(runway);

        // Draw the white runway markings (dashes)
        int dashCount = (int)(pLongueur / Config::DASH_SPACING);
        for (int i = 0; i < dashCount; ++i) {
            sf::RectangleShape dash(sf::Vector2f(Config::DASH_WIDTH, Config::DASH_HEIGHT));
            dash.setFillColor(sf::Color::White);
            // Center the dash vertically on the runway
            float dashOffset = (Config::RUNWAY_HEIGHT - Config::DASH_HEIGHT) / 2.0f;
            dash.setPosition({runwayScreenX + 50.0f + (i * Config::DASH_SPACING), oceanSurfaceY + dashOffset});
            window.draw(dash);
        }
    }
}
