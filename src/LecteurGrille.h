#pragma once
#include <string>
#include "EtatMort.h"
#include "EtatObstacle.h"
#include "EtatVivant.h"
#include "Grille.h"

// Lit une grille depuis un fichier texte.
// Format : première ligne "largeur hauteur", puis hauteur lignes de largeur valeurs :
//   0 = morte, 1 = vivante, 2 = obstacle mort, 3 = obstacle vivant.
// Lève std::runtime_error (message lisible) si le fichier est absent ou mal formé.
class LecteurGrille {
public:
    Grille lire(const std::string& chemin, TypeTopologie type) const;
};
