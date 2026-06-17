#include "repository/AvionRepository.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>
#include "utils/Utils.h"


Avion* AvionRepository::loadFromFile(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file: " + filepath);
    }

    std::string line;
    if (!std::getline(file, line)) {
        throw std::runtime_error("File is empty: " + filepath);
    }

    // Split the line by ';'
    std::vector<std::string> tokens;
    std::stringstream ss(line);
    std::string token;
    while (std::getline(ss, token, ';')) {
        tokens.push_back(token);
    }

    // Require exactly 10 fields: Nom;vx;vy;altitude;distance;decrochage;gx;gy;gxmin;gymin
    if (tokens.size() < 10) {
        throw std::runtime_error("Invalid file format. Expected 10 fields.");
    }

    Avion* avion = new Avion();
    avion->setNom(tokens[0]);

    avion->setVx(std::stof(tokens[1]));
    avion->setVy(std::stof(tokens[2]));
    avion->setAltitude(std::stof(tokens[3]));
    avion->setDistancePiste(std::stof(tokens[4]));
    avion->setVDecrochage(std::stof(tokens[5]));

    float gx = std::stof(tokens[6]);
    float gy = std::stof(tokens[7]);
    avion->setAccelerationX(gx);
    avion->setAccelerationY(gy);

    avion->setAccelerationXMin(std::stof(tokens[8]));
    avion->setAccelerationYMin(std::stof(tokens[9]));

    // currentGamma starts at 0 (no maneuver applied yet)
    avion->setCurrentGammaX(0.0f);
    avion->setCurrentGammaY(0.0f);

    return avion;
}

std::vector<Avion*> AvionRepository::loadAllFromFile(const std::string& filepath) {
    std::vector<Avion*> avions;
    std::ifstream file(filepath);
    if (!file.is_open()) return avions;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::vector<std::string> tokens;
        std::stringstream ss(line);
        std::string token;
        while (std::getline(ss, token, ';')) {
            tokens.push_back(token);
        }

        if (tokens.size() < 10) continue; // skip invalid lines

        try {
            Avion* avion = new Avion();
            avion->setNom(tokens[0]);
            avion->setVx(std::stof(tokens[1]));
            avion->setVy(std::stof(tokens[2]));
            avion->setAltitude(std::stof(tokens[3]));
            avion->setDistancePiste(std::stof(tokens[4]));
            avion->setVDecrochage(std::stof(tokens[5]));
            avion->setAccelerationX(std::stof(tokens[6]));
            avion->setAccelerationY(std::stof(tokens[7]));
            avion->setAccelerationXMin(std::stof(tokens[8]));
            avion->setAccelerationYMin(std::stof(tokens[9]));
            avion->setCurrentGammaX(0.0f);
            avion->setCurrentGammaY(0.0f);

            avions.push_back(avion);
        } catch (...) {
            // Ignore parse errors for individual lines
        }
    }
    return avions;
}

void AvionRepository::save(const Avion& avion, const std::string& filepath) {
    std::ofstream file(filepath, std::ios::app);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file to save: " + filepath);
    }
    file << "\n" << avion.getNom() << ";"
         << avion.getVx() << ";"
         << avion.getVy() << ";"
         << avion.getAltitude() << ";"
         << avion.getDistancePiste() << ";"
         << avion.getVDecrochage() << ";"
         << avion.getAccelerationX() << ";"
         << avion.getAccelerationY() << ";"
         << avion.getAccelerationXMin() << ";"
         << avion.getAccelerationYMin();
}

void AvionRepository::screenshot(const Avion& avion, const GameState& state, const std::string& filepath) {
    std::ofstream file(filepath, std::ios::app);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file to save: " + filepath);
    }

    float elapsed   = state.getElapsed();

    file << "\n Nom: " << avion.getNom() << "\n Vx: "
         << avion.getVx() << "\n Vy: "
         << avion.getVy() << "\n Altitude: "
         << avion.getAltitude() << "\n d_piste: "
         << avion.getDistancePiste() << "\n current_ax: "
         << avion.getCurrentGammaX() << "\n current_ay: "
         << avion.getCurrentGammaY() << "\n Time: "
         << Utils::toHour(elapsed) << "\n";
}
