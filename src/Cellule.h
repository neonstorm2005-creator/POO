// Cellule : une case de la grille.
// Elle laisse son état décider de la suite.
#pragma once
#include "Etat.h"

class RegleDeVie;

class Cellule {
public:
    Cellule();  // morte par défaut
    explicit Cellule(EtatPtr etatInitial);

    bool estVivante() const;
    bool estObstacle() const;

    // Renvoie la cellule de la génération suivante.
    Cellule evoluer(const RegleDeVie& regle, int voisinesVivantes) const;

private:
    EtatPtr etat;
};
