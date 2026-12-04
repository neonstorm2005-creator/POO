// =============================================================================
// TopologiePlane.h
// Grille plane : une case située en dehors de la grille n'existe pas.
// =============================================================================
#pragma once
#include "Topologie.h"

class TopologiePlane : public Topologie {
public:
    TopologiePlane(int largeurGrille, int hauteurGrille);

    std::optional<Position> resoudre(Position p, int dx, int dy) const override;
};
