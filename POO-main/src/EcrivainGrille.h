// =============================================================================
// EcrivainGrille.h
// Écrit une grille dans un fichier texte, au même format que le fichier
// d'entrée. Chaque génération est écrite dans <dossier>/generation_<n>.txt.
// Le dossier est créé s'il n'existe pas encore.
// =============================================================================
#pragma once
#include <fstream>
#include <string>
#include "Grille.h"

class EcrivainGrille {
public:
    void ecrire(const Grille& grille, const std::string& dossier, int generation) const;

private:
    void ecrireLigne(std::ofstream& fichier, const Grille& grille, int y) const;
    int valeurCellule(const Cellule& cellule) const;
};
