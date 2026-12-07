// =============================================================================
// Topologie.h
// Classe abstraite : la forme de la grille (plane ou torique).
// resoudre() donne la position de la voisine située au déplacement (dx, dy)
// de p, ou "rien" (std::nullopt) si cette voisine n'existe pas.
// Grille peut ainsi compter ses voisines sans savoir quelle est sa forme.
//
// Encore un patron "Strategy" : la façon de gérer les bords est un objet
// qu'on peut remplacer. C'est ce qui a permis d'ajouter le bonus 1 (grille
// torique) sans toucher au code de Grille.
// =============================================================================
#pragma once
#include <memory>
#include <optional>
#include "Position.h"

// Les deux formes de grille proposées.
// enum class (énumération "fortement typée") : on écrit TypeTopologie::Plane,
// les noms ne polluent pas le reste du code et ne se convertissent pas
// implicitement en int, contrairement à un enum classique.
enum class TypeTopologie { Plane, Torique };

class Topologie {
public:
    // Constructeur appelé par les classes filles (TopologiePlane, TopologieTorique)
    // pour remplir largeur et hauteur.
    Topologie(int largeurGrille, int hauteurGrille);
    virtual ~Topologie() = default;

    // Méthode de classe (static) : crée la topologie qui correspond au type demandé.
    // C'est une "méthode de fabrique" : le reste du programme demande juste
    // un type, sans connaître les classes concrètes ni faire de new lui-même.
    static std::shared_ptr<Topologie> creer(TypeTopologie type, int largeurGrille, int hauteurGrille);

    // std::optional<Position> contient soit une Position, soit rien.
    // Virtuelle pure : chaque topologie a sa propre façon de gérer les bords.
    virtual std::optional<Position> resoudre(Position p, int dx, int dy) const = 0;

    // protected : invisibles de l'extérieur, mais accessibles aux classes filles,
    // qui en ont besoin pour tester ou "replier" les coordonnées.
protected:
    int largeur;
    int hauteur;
};
