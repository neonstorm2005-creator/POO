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

// Polymorphisme : selon le type réel de l'état (EtatVivant, EtatMort ou EtatObstacle),
// c'est la bonne version de suivant() qui est appelée.
Cellule Cellule::evoluer(const RegleDeVie& regle, int voisinesVivantes) const {
    return Cellule(etat->suivant(regle, voisinesVivantes));
}
