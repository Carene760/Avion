#pragma once

// config/Config.h
// Provides highly maintainable global constants for the Avion project.
// Storing them here makes balancing, debugging, and styling beginner-friendly.

namespace Config {
    // --- Window Settings ---
    constexpr unsigned int WINDOW_WIDTH = 800;
    constexpr unsigned int WINDOW_HEIGHT = 600;
    constexpr unsigned int FRAMERATE_LIMIT = 60;

    // --- Physics / Gameplay Settings ---
    constexpr float STALL_FALL_SPEED = 800.0f;     // m/s plane falls when stalled
    constexpr float PARALLAX_FACTOR = 0.5f;        // 1m altitude = 0.5px offset
    
    // --- Render Dimensions ---
    constexpr float PLANE_SCREEN_X = 150.0f;       // Plane fixed horizontal position
    constexpr float PLANE_WIDTH = 60.0f;
    constexpr float PLANE_HEIGHT = 20.0f;
    
    // --- Runway Settings ---
    constexpr float RUNWAY_HEIGHT = 40.0f;
    constexpr float DASH_WIDTH = 40.0f;
    constexpr float DASH_HEIGHT = 5.0f;
    constexpr float DASH_SPACING = 80.0f;

    // --- Input Settings ---
    constexpr float KEY_INITIAL_DELAY = 0.35f;     // Wait 0.35s before rapid fire starts
    constexpr float KEY_REPEAT_RATE = 0.05f;       // Fire every 0.05s during rapid fire

    // --- Rendering Colors & Offsets ---
    constexpr float OCEAN_SURFACE_OFFSET = 20.0f;  // Distance from plane center to ocean at 0 altitude
    // Notice how extracting colors here makes themes (like "Night Mode") much easier later!
    // We could replace these with sf::Color(r, g, b) but to avoid including SFML headers here, 
    // it's better to store hex or RGB constants. The view will convert them.
}

