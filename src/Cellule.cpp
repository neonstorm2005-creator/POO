// =============================================================================
// Cellule.cpp
// Une cellule ne fait presque rien elle-même : chaque méthode transmet la
// question à son état. C'est ce qu'on appelle de la délégation.
// =============================================================================
#include "Cellule.h"
// On a besoin de EtatMort ici (et pas dans le .h) : seul le constructeur par
// défaut l'utilise. Inclure le minimum dans les .h limite les dépendances.
#include "EtatMort.h"

// Liste d'initialisation (après les ":") : l'attribut etat est construit
// directement avec la bonne valeur, au lieu d'être créé puis réaffecté dans
// le corps du constructeur. Le corps {} est donc vide.
Cellule::Cellule() : etat(EtatMort::instance()) {}

Cellule::Cellule(EtatPtr etatInitial) : etat(etatInitial) {}

// etat est un pointeur (intelligent) : on utilise -> pour appeler une méthode
// de l'objet pointé, comme avec un pointeur classique.
bool Cellule::estVivante() const {
    return etat->estVivant();
}

bool Cellule::estObstacle() const {
    return etat->estObstacle();
}

// Polymorphisme : selon le type réel de l'état (EtatVivant, EtatMort ou EtatObstacle),
// c'est la bonne version de suivant() qui est appelée.
// Aucun if/switch sur le type ici : c'est la liaison dynamique (méthode
// virtuelle) qui fait le travail à l'exécution.
Cellule Cellule::evoluer(const RegleDeVie& regle, int voisinesVivantes) const {
    // On renvoie une NOUVELLE cellule : l'ancienne n'est pas touchée, ce qui
    // permet de lire la génération t pendant qu'on construit la génération t+1.
    return Cellule(etat->suivant(regle, voisinesVivantes));
}
