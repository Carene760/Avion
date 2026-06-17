#pragma once

// MODEL: Stores all the data of the plane.
// No logic here, just data + getters/setters.
#include <string>

class Avion {
private:
    std::string nom;        // Plane name
    float vx;               // Horizontal speed (m/s)
    float vy;               // Vertical speed   (m/s)
    float altitude;         // Current altitude  (m)
    float distancePiste;    // Distance to runway (m)
    float vDecrochage;      // Stall speed (m/s)
    float accelerationX;    // How much vx changes per key press
    float accelerationY;    // How much vy changes per key press
    float accelerationXMin; // Minimum allowed accelerationX
    float accelerationYMin; // Minimum allowed accelerationY
    float currentGammaX;    // Active gamma X (used in physics, can decrease toward min)
    float currentGammaY;    // Active gamma Y (used in physics, can decrease toward min)
    bool  enDecrochage;     // True when the plane has stalled (vx < vDecrochage while in the air)
    bool  enCoulee;         // True when the plane hits water at altitude 0

public:
    Avion(); // Constructor — sets default values

    // --- Getters ---
    std::string getNom()      const { return nom; }
    float getVx()             const { return vx; }
    float getVy()             const { return vy; }
    float getAltitude()       const { return altitude; }
    float getDistancePiste()  const { return distancePiste; }
    float getVDecrochage()    const { return vDecrochage; }
    float getAccelerationX()  const { return accelerationX; }
    float getAccelerationY()  const { return accelerationY; }
    float getAccelerationXMin() const { return accelerationXMin; }
    float getAccelerationYMin() const { return accelerationYMin; }

    // --- Setters ---
    void setNom(const std::string& n){ nom = n; }
    void setVx(float v)              { vx = v; }
    void setVy(float v)              { vy = v; }
    void setAltitude(float a)        { altitude = a; }
    void setDistancePiste(float d)   { distancePiste = d; }
    void setVDecrochage(float v)     { vDecrochage = v; }
    void setAccelerationX(float a)   { accelerationX = a; }
    void setAccelerationY(float a)   { accelerationY = a; }
    void setAccelerationXMin(float a){ accelerationXMin = a; }
    void setAccelerationYMin(float a){ accelerationYMin = a; }

    // Current active gamma (displayed in HUD, modified by gameplay)
    float getCurrentGammaX()  const { return currentGammaX; }
    float getCurrentGammaY()  const { return currentGammaY; }
    void setCurrentGammaX(float g)  { currentGammaX = g; }
    void setCurrentGammaY(float g)  { currentGammaY = g; }

    // Stall flag
    bool getEnDecrochage() const    { return enDecrochage; }
    void setEnDecrochage(bool b)    { enDecrochage = b; }

    // Coulee flag
    bool getEnCoulee() const        { return enCoulee; }
    void setEnCoulee(bool b)        { enCoulee = b; }
};