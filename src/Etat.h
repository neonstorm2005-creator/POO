// Etat : classe abstraite pour l'état d'une cellule.
// Chaque sous-classe calcule son état suivant.
// Un même état est partagé par toutes les cellules.
#pragma once
#include <memory>

class Etat;
class RegleDeVie;

// Pointeur partagé vers un état qui ne change pas.
using EtatPtr = std::shared_ptr<const Etat>;

class Etat {
public:
    virtual ~Etat() = default;

    virtual bool estVivant() const = 0;

    // Faux sauf pour EtatObstacle.
    virtual bool estObstacle() const;

    // État de la génération suivante.
    virtual EtatPtr suivant(const RegleDeVie& regle, int voisinesVivantes) const = 0;
};
