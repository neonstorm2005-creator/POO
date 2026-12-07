// =============================================================================
// Etat.h
// Classe abstraite : l'état d'une cellule (vivant, mort ou obstacle).
// Chaque sous-classe calcule elle-même son état suivant avec suivant() :
// c'est le polymorphisme qui choisit la bonne version, selon le type réel.
//
// EtatPtr est un pointeur partagé (shared_ptr) vers un état constant.
// Un état ne contient aucune information propre à une cellule : on peut donc
// partager le même objet entre toutes les cellules (voir instance()).
//
// Hiérarchie :
//   Etat (abstraite)
//    |-- EtatVivant
//    |-- EtatMort
//    `-- EtatObstacle (bonus 2)
// =============================================================================
#pragma once
#include <memory>  // std::shared_ptr

// Déclarations anticipées : Etat doit être connu pour écrire le "using" juste
// en dessous, et RegleDeVie n'est utilisée que par référence.
class Etat;
class RegleDeVie;

// Alias de type : au lieu d'écrire std::shared_ptr<const Etat> partout, on écrit EtatPtr.
// - shared_ptr : pointeur intelligent qui libère l'objet tout seul quand plus
//   personne ne l'utilise (pas de delete à écrire, pas de fuite mémoire).
// - const Etat : on pointe vers un état qu'on ne peut pas modifier. C'est ce
//   qui rend le partage entre cellules sûr, même entre plusieurs threads.
using EtatPtr = std::shared_ptr<const Etat>;

class Etat {
public:
    // Destructeur virtuel : OBLIGATOIRE dans une classe de base polymorphe.
    // Sans lui, détruire un EtatVivant via un pointeur sur Etat n'appellerait
    // que le destructeur d'Etat (comportement indéfini).
    // "= default" : on garde le comportement standard, on le rend juste virtuel.
    virtual ~Etat() = default;

    // "= 0" : méthode virtuelle pure. Etat ne sait pas y répondre, chaque
    // classe fille DOIT la redéfinir. Une seule méthode pure suffit à rendre
    // la classe abstraite : on ne peut pas faire "new Etat()".
    virtual bool estVivant() const = 0;

    // Par défaut un état n'est pas un obstacle : seul EtatObstacle redéfinit cette méthode.
    // Virtuelle mais pas pure : elle a une implémentation par défaut (dans Etat.cpp)
    // que les classes filles peuvent garder ou remplacer.
    virtual bool estObstacle() const;

    // Calcule l'état de la génération suivante.
    // L'état ne connaît pas les règles : il les reçoit en paramètre et pose
    // la bonne question (naitre ou survivre) selon ce qu'il est.
    virtual EtatPtr suivant(const RegleDeVie& regle, int voisinesVivantes) const = 0;
};
