#pragma once

#include <string>

// MODEL: Runway (Piste)
class Piste {
private:
    std::string nom;
    float longueur;

public:
    Piste(const std::string& nom, float longueur) : nom(nom), longueur(longueur) {}

    const std::string& getNom() const { return nom; }
    float getLongueur() const { return longueur; }
};
