// =============================================================================
// LecteurGrille.h
// Lit la grille de départ dans un fichier texte (format du sujet) :
//   - première ligne : nombre de lignes puis nombre de colonnes (ex. "5 10") ;
//   - puis la matrice des cellules : 0 = morte, 1 = vivante
//     (bonus obstacles : 2 = obstacle mort, 3 = obstacle vivant).
// Si le fichier est absent ou mal formé, lire() lève une std::runtime_error
// avec un message qui explique le problème.
// =============================================================================
#pragma once
#include <fstream>
#include <string>
#include "Etat.h"
#include "Grille.h"
#include "Topologie.h"

class LecteurGrille {
public:
    Grille lire(const std::string& chemin, TypeTopologie type) const;

private:
    void lireTaille(std::ifstream& fichier, int& largeur, int& hauteur) const;
    void lireCellules(std::ifstream& fichier, Grille& grille) const;
    EtatPtr lireEtat(std::ifstream& fichier, int x, int y) const;
};
