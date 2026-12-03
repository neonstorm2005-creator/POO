// =============================================================================
// Etat.h
// Classe abstraite : l'état d'une cellule (vivant, mort ou obstacle).
// Chaque sous-classe calcule elle-même son état suivant avec suivant() :
// c'est le polymorphisme qui choisit la bonne version, selon le type réel.
//
// EtatPtr est un pointeur partagé (shared_ptr) vers un état constant.
// Un état ne contient aucune information propre à une cellule : on peut donc
// partager le même objet entre toutes les cellules (voir instance()).
// =============================================================================
#pragma once
#include <memory>

class Etat;
class RegleDeVie;

using EtatPtr = std::shared_ptr<const Etat>;

class Etat {
public:
    virtual ~Etat() = default;

    virtual bool estVivant() const = 0;

    // Par défaut un état n'est pas un obstacle : seul EtatObstacle redéfinit cette méthode.
    virtual bool estObstacle() const;

    // Calcule l'état de la génération suivante.
    virtual EtatPtr suivant(const RegleDeVie& regle, int voisinesVivantes) const = 0;
};
