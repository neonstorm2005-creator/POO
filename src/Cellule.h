// =============================================================================
// Cellule.h
// Une case de la grille. Elle possède un état (EtatPtr) et délègue tout à cet
// état : la cellule ne connaît pas les règles du jeu.
//
// C'est le patron de conception "State" : au lieu d'avoir un booléen vivant
// et des if partout, la cellule contient un objet État, et c'est cet objet
// qui sait comment se comporter. Pour ajouter un nouveau type de cellule
// (comme les obstacles du bonus 2), on ajoute une classe d'état, sans toucher
// à Cellule (principe ouvert/fermé, le "O" de SOLID).
// =============================================================================
#pragma once
#include "Etat.h"

// Déclaration anticipée (forward declaration) : on dit juste au compilateur
// "RegleDeVie est une classe qui existe". Ça suffit ici car on ne l'utilise
// que par référence ; pas besoin d'inclure tout RegleDeVie.h, ce qui accélère
// la compilation et évite des inclusions circulaires.
class RegleDeVie;

class Cellule {
public:
    // Constructeur par défaut : indispensable pour pouvoir créer un
    // std::vector<Cellule> d'une taille donnée (voir le constructeur de Grille).
    Cellule();  // une cellule créée sans état est morte
    // explicit : interdit la conversion implicite EtatPtr -> Cellule.
    // Sans lui, on pourrait écrire "Cellule c = unEtat;" par accident.
    explicit Cellule(EtatPtr etatInitial);

    // Méthodes const : elles lisent la cellule sans la modifier.
    bool estVivante() const;
    bool estObstacle() const;

    // Renvoie la cellule de la génération suivante (la cellule actuelle n'est pas modifiée).
    // Le nombre de voisines est calculé par la Grille (c'est elle qui connaît
    // les cases autour) : la cellule, elle, ne voit que ce nombre.
    Cellule evoluer(const RegleDeVie& regle, int voisinesVivantes) const;

private:
    // Seul attribut : un pointeur partagé vers l'état. La cellule est donc très
    // légère (un shared_ptr), ce qui compte quand la grille en contient des milliers.
    EtatPtr etat;
};
