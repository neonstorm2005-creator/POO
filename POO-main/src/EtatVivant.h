// =============================================================================
// EtatVivant.h
// Cellule vivante : elle survit ou meurt selon RegleDeVie::survivre().
// =============================================================================
#pragma once
#include "Etat.h"

class EtatVivant : public Etat {
public:
    // Renvoie l'état vivant partagé par toutes les cellules (créé une seule fois).
    static EtatPtr instance();

    bool estVivant() const override;
    EtatPtr suivant(const RegleDeVie& regle, int voisinesVivantes) const override;
};
