#pragma once
#include <string>
#include <vector>
#include "../src/Grille.h"

// Tests de la logique métier, sans console ni SFML.
// verifier() fait évoluer une grille initiale pendant n itérations
// et compare le résultat à la grille attendue.
class TestsUnitaires {
public:
    // Vrai si la grille obtenue après n itérations est identique à la grille attendue.
    bool verifier(const Grille& initiale, const Grille& attendue, int n) const;

    // Lance tous les cas de test, affiche le bilan et renvoie le nombre d'échecs.
    int lancerTous() const;

private:
    // Construit une grille à partir de lignes de chiffres
    // (0 = morte, 1 = vivante, 2 = obstacle mort, 3 = obstacle vivant).
    static Grille grilleDepuis(const std::vector<std::string>& lignes,
                               TypeTopologie type = TypeTopologie::Plane);
};
