// EcrivainGrille : écrit une grille dans un fichier texte.
// Même format que le fichier d'entrée.
// Fichier créé : <dossier>/generation_<n>.txt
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
