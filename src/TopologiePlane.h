// TopologiePlane : grille avec des bords.
// Pas de voisine hors de la grille.
#pragma once
#include "Topologie.h"

class TopologiePlane : public Topologie {
public:
    TopologiePlane(int largeurGrille, int hauteurGrille);

    std::optional<Position> resoudre(Position p, int dx, int dy) const override;
};
