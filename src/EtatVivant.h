// =============================================================================
// EtatVivant.h
// Cellule vivante : elle survit ou meurt selon RegleDeVie::survivre().
// =============================================================================
#pragma once
#include "Etat.h"

// Même structure que EtatMort : un état "sans données", partagé par toutes
// les cellules vivantes grâce à instance().
class EtatVivant : public Etat {
public:
    // Renvoie l'état vivant partagé par toutes les cellules (créé une seule fois).
    static EtatPtr instance();

    // override : redéfinition contrôlée par le compilateur des méthodes d'Etat.
    bool estVivant() const override;
    EtatPtr suivant(const RegleDeVie& regle, int voisinesVivantes) const override;
};
