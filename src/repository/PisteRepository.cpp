#include "repository/PisteRepository.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>

Piste* PisteRepository::loadFromFile(const std::string& filepath) {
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

    // Require at least 2 fields: Nom;Longueur
    if (tokens.size() < 2) {
        throw std::runtime_error("Invalid file format. Expected Nom;Longueur");
    }

    std::string nom = tokens[0];
    float longueur = std::stof(tokens[1]);

    return new Piste(nom, longueur);
}

std::vector<Piste*> PisteRepository::loadAllFromFile(const std::string& filepath) {
    std::vector<Piste*> pistes;
    std::ifstream file(filepath);
    if (!file.is_open()) return pistes;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::vector<std::string> tokens;
        std::stringstream ss(line);
        std::string token;
        while (std::getline(ss, token, ';')) {
            tokens.push_back(token);
        }

        if (tokens.size() < 2) continue; // skip invalid lines

        try {
            std::string nom = tokens[0];
            float longueur = std::stof(tokens[1]);
            pistes.push_back(new Piste(nom, longueur));
        } catch (...) {
            // Ignore parse errors for individual lines
        }
    }
    return pistes;
}

void PisteRepository::save(const Piste& piste, const std::string& filepath) {
    std::ofstream file(filepath, std::ios::app);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file to save: " + filepath);
    }
    file << "\n" << piste.getNom() << ";" << piste.getLongueur();
}
