#include "model/Avion.h"

// Default values for the plane — these can later be replaced by file loading.
Avion::Avion()
    : vx(200.0f)           // Starting horizontal speed: 200 m/s
    , vy(0.0f)             // Starting vertical speed: 0 (level flight)
    , altitude(1000.0f)    // Starting altitude: 1000 m
    , distancePiste(5000.0f) // 5 km to the runway
    , vDecrochage(80.0f)   // Stall speed: 80 m/s
    , accelerationX(10.0f) // Each key press changes vx by 10 m/s
    , accelerationY(10.0f) // Each key press changes vy by 10 m/s
    , accelerationXMin(-50.0f) // Floor for currentGammaX: 5 presses of -10 each
    , accelerationYMin(-50.0f) // Floor for currentGammaY
    , currentGammaX(0.0f)   // Starts at 0: no maneuver applied yet
    , currentGammaY(0.0f)
    , enDecrochage(false)  // Not stalled at start
    , enCoulee(false)
{
    // Nothing else needed — values are set above
}
