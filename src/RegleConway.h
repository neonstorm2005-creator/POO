// RegleConway : les règles de Conway.
// Naissance avec 3 voisines vivantes.
// Survie avec 2 ou 3 voisines vivantes.
#pragma once
#include "RegleDeVie.h"

class RegleConway : public RegleDeVie {
public:
    bool naitre(int voisinesVivantes) const override;
    bool survivre(int voisinesVivantes) const override;
};
