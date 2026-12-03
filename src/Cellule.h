// =============================================================================
// Cellule.h
// Une case de la grille. Elle possède un état (EtatPtr) et délègue tout à cet
// état : la cellule ne connaît pas les règles du jeu.
// =============================================================================
#pragma once
#include "Etat.h"

class RegleDeVie;

class Cellule {
public:
    Cellule();  // une cellule créée sans état est morte
    explicit Cellule(EtatPtr etatInitial);

    bool estVivante() const;
    bool estObstacle() const;

    // Renvoie la cellule de la génération suivante (la cellule actuelle n'est pas modifiée).
    Cellule evoluer(const RegleDeVie& regle, int voisinesVivantes) const;

private:
    EtatPtr etat;
};
