// EtatObstacle : cellule obstacle (bonus 2).
// Son état ne change jamais.
// Un obstacle vivant compte comme voisine vivante.
#pragma once
#include "Etat.h"

class EtatObstacle : public Etat {
public:
    explicit EtatObstacle(bool estVivantAuDepart);

    // Renvoie l'obstacle vivant ou l'obstacle mort partagé.
    static EtatPtr instance(bool vivant);

    bool estVivant() const override;
    bool estObstacle() const override;

    // Renvoie toujours le même état.
    EtatPtr suivant(const RegleDeVie& regle, int voisinesVivantes) const override;

private:
    bool vivant;
};
