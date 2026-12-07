// =============================================================================
// TopologiePlane.h
// Grille plane : une case située en dehors de la grille n'existe pas.
// Une cellule dans un coin n'a donc que 3 voisines possibles, et une cellule
// sur un bord seulement 5 (c'est le fonctionnement de base demandé par le sujet).
// =============================================================================
#pragma once
#include "Topologie.h"

class TopologiePlane : public Topologie {
public:
    TopologiePlane(int largeurGrille, int hauteurGrille);

    std::optional<Position> resoudre(Position p, int dx, int dy) const override;
};
