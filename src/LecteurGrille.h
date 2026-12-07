// LecteurGrille : lit la grille de départ dans un fichier.
// Première ligne : lignes puis colonnes.
// Ensuite : 0 morte, 1 vivante, 2 obstacle mort, 3 obstacle vivant.
// Erreur si le fichier est absent ou mal écrit.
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
