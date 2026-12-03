// =============================================================================
// EtatMort.h
// Cellule morte : elle naît ou reste morte selon RegleDeVie::naitre().
// =============================================================================
#pragma once
#include "Etat.h"

class EtatMort : public Etat {
public:
    // Renvoie l'état mort partagé par toutes les cellules (créé une seule fois).
    static EtatPtr instance();

    bool estVivant() const override;
    EtatPtr suivant(const RegleDeVie& regle, int voisinesVivantes) const override;
};
