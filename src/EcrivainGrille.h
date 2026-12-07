// =============================================================================
// EcrivainGrille.h
// Écrit une grille dans un fichier texte, au même format que le fichier
// d'entrée. Chaque génération est écrite dans <dossier>/generation_<n>.txt.
// Le dossier est créé s'il n'existe pas encore.
//
// L'écriture de fichiers est séparée de la Grille : la grille gère les
// cellules, l'écrivain gère le format du fichier. Une classe = une
// responsabilité (le "S" de SOLID). Si un jour le format change, on ne
// modifie que cette classe.
// =============================================================================
#pragma once
#include <fstream>  // std::ofstream (flux de sortie vers un fichier)
#include <string>
#include "Grille.h"

class EcrivainGrille {
public:
    // Écrit la grille dans le fichier generation_<generation>.txt du dossier donné.
    // Lève une std::runtime_error si le fichier ne peut pas être créé.
    void ecrire(const Grille& grille, const std::string& dossier, int generation) const;

private:
    // Écrit la ligne y de la grille. Le flux est passé par référence (non const) :
    // écrire dedans modifie son état, et on ne peut de toute façon pas copier un flux.
    void ecrireLigne(std::ofstream& fichier, const Grille& grille, int y) const;
    // Convertit une cellule en chiffre : 0 morte, 1 vivante, 2 obstacle mort, 3 obstacle vivant.
    int valeurCellule(const Cellule& cellule) const;
};
