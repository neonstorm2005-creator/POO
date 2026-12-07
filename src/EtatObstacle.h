// =============================================================================
// EtatObstacle.h
// Cellule obstacle (bonus) : son état n'évolue jamais.
// Un obstacle est vivant (il compte comme voisine vivante) ou mort.
//
// Ce bonus a été ajouté SANS modifier Cellule, Grille ni les règles :
// une nouvelle sous-classe d'Etat a suffi. C'est exactement ce que permet
// le patron State + le polymorphisme (principe ouvert/fermé).
// =============================================================================
#pragma once
#include "Etat.h"

class EtatObstacle : public Etat {
public:
    // explicit : pas de conversion implicite bool -> EtatObstacle.
    // Le constructeur reste public car std::make_shared doit pouvoir l'appeler.
    explicit EtatObstacle(bool estVivantAuDepart);

    // Renvoie l'obstacle vivant ou l'obstacle mort, partagés par toutes les cellules.
    // Contrairement à EtatVivant/EtatMort, il y a ici DEUX instances partagées,
    // une par valeur possible du booléen.
    static EtatPtr instance(bool vivant);

    bool estVivant() const override;
    // Seule classe qui redéfinit estObstacle() (Etat renvoie false par défaut).
    bool estObstacle() const override;

    // Un obstacle garde son état : il renvoie toujours le même état.
    EtatPtr suivant(const RegleDeVie& regle, int voisinesVivantes) const override;

private:
    // Contrairement aux deux autres états, celui-ci a une donnée : il faut
    // savoir si l'obstacle est vivant ou mort.
    bool vivant;
};
