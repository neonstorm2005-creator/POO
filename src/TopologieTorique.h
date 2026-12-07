// TopologieTorique : les bords se rejoignent (bonus 1).
// La dernière colonne touche la première.
// La dernière ligne touche la première.
#pragma once
#include "Topologie.h"

class TopologieTorique : public Topologie {
public:
    TopologieTorique(int largeurGrille, int hauteurGrille);

    std::optional<Position> resoudre(Position p, int dx, int dy) const override;
};
