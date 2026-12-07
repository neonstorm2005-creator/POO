// EtatMort : cellule morte.
// Elle naît si la règle le permet.
#pragma once
#include "Etat.h"

class EtatMort : public Etat {
public:
    // Renvoie l'état mort partagé.
    static EtatPtr instance();

    bool estVivant() const override;
    EtatPtr suivant(const RegleDeVie& regle, int voisinesVivantes) const override;
};
