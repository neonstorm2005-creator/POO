// =============================================================================
// RegleConway.h
// Règles de John Conway :
//   - une cellule morte avec exactement 3 voisines vivantes devient vivante ;
//   - une cellule vivante avec 2 ou 3 voisines vivantes reste vivante, sinon elle meurt.
// =============================================================================
#pragma once
#include "RegleDeVie.h"

class RegleConway : public RegleDeVie {
public:
    bool naitre(int voisinesVivantes) const override;
    bool survivre(int voisinesVivantes) const override;
};
