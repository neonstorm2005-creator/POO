// EtatVivant : cellule vivante.
// Elle survit si la règle le permet.
#pragma once
#include "Etat.h"

class EtatVivant : public Etat {
public:
    // Renvoie l'état vivant partagé.
    static EtatPtr instance();

    bool estVivant() const override;
    EtatPtr suivant(const RegleDeVie& regle, int voisinesVivantes) const override;
};
