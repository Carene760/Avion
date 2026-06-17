#pragma once

#include <string>
#include <vector>
#include "model/Avion.h"
#include "model/GameState.h"


// REPOSITORY: Handles loading Avion data from a file.
// This is separate from the Model — the Model just stores data,
// the Repository knows how to read/write it from disk.
class AvionRepository {
public:
    // Reads a file formatted as: Nom;vx;vy;altitude;distance;vDecrochage;gx;gy;gxmin;gymin
    // Returns a dynamically allocated Avion on success, or throws on failure.
    static Avion* loadFromFile(const std::string& filepath);

    // Loads all airplanes from the file
    static std::vector<Avion*> loadAllFromFile(const std::string& filepath);

    // Appends an airplane to the file
    static void save(const Avion& avion, const std::string& filepath);
    static void screenshot(const Avion& avion, const GameState& state, const std::string& filepath);

};
