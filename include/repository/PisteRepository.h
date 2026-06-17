#pragma once

#include <string>
#include <vector>
#include "model/Piste.h"

// REPOSITORY: Handles loading Piste (runway) data from a file.
class PisteRepository {
public:
    // Reads a file formatted as: Nom;Longueur
    // Returns a dynamically allocated Piste on success, or throws on failure.
    static Piste* loadFromFile(const std::string& filepath);

    // Loads all runways from the file
    static std::vector<Piste*> loadAllFromFile(const std::string& filepath);

    // Appends a runway to the file
    static void save(const Piste& piste, const std::string& filepath);
};
