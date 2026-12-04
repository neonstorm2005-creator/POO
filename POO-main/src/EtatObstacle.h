// =============================================================================
// EtatObstacle.h
// Cellule obstacle (bonus) : son état n'évolue jamais.
// Un obstacle est vivant (il compte comme voisine vivante) ou mort.
// =============================================================================
#pragma once
#include "Etat.h"

class EtatObstacle : public Etat {
public:
    explicit EtatObstacle(bool estVivantAuDepart);

    // Renvoie l'obstacle vivant ou l'obstacle mort, partagés par toutes les cellules.
    static EtatPtr instance(bool vivant);

    bool estVivant() const override;
    bool estObstacle() const override;

    // Un obstacle garde son état : il renvoie toujours le même état.
    EtatPtr suivant(const RegleDeVie& regle, int voisinesVivantes) const override;

private:
    bool vivant;
};
