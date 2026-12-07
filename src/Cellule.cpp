// Cellule : demande à son état ce qu'il devient.
#include "Cellule.h"
#include "EtatMort.h"

Cellule::Cellule() : etat(EtatMort::instance()) {}

Cellule::Cellule(EtatPtr etatInitial) : etat(etatInitial) {}

bool Cellule::estVivante() const {
    return etat->estVivant();
}

bool Cellule::estObstacle() const {
    return etat->estObstacle();
}

// Polymorphisme : la version de suivant() dépend du vrai type de l'état.
Cellule Cellule::evoluer(const RegleDeVie& regle, int voisinesVivantes) const {
    return Cellule(etat->suivant(regle, voisinesVivantes));
}
