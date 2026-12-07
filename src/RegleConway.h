// =============================================================================
// RegleConway.h
// Règles de John Conway :
//   - une cellule morte avec exactement 3 voisines vivantes devient vivante ;
//   - une cellule vivante avec 2 ou 3 voisines vivantes reste vivante, sinon elle meurt.
//
// On la note souvent B3/S23 ("Born" avec 3, "Survives" avec 2 ou 3).
// =============================================================================
#pragma once
#include "RegleDeVie.h"

// Classe concrète : elle redéfinit les deux méthodes pures, on peut donc
// créer des objets RegleConway (ce qui est fait dans Application avec make_shared).
class RegleConway : public RegleDeVie {
public:
    bool naitre(int voisinesVivantes) const override;
    bool survivre(int voisinesVivantes) const override;
};
