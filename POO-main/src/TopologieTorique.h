// =============================================================================
// TopologieTorique.h
// Grille torique (bonus) : les bords sont reliés.
// La colonne 0 est voisine de la colonne largeur - 1, et la ligne 0 de la
// ligne hauteur - 1 : une voisine existe donc toujours.
// =============================================================================
#pragma once
#include "Topologie.h"

class TopologieTorique : public Topologie {
public:
    TopologieTorique(int largeurGrille, int hauteurGrille);

    std::optional<Position> resoudre(Position p, int dx, int dy) const override;
};
