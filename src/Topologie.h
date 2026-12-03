// =============================================================================
// Topologie.h
// Classe abstraite : la forme de la grille (plane ou torique).
// resoudre() donne la position de la voisine située au déplacement (dx, dy)
// de p, ou "rien" (std::nullopt) si cette voisine n'existe pas.
// Grille peut ainsi compter ses voisines sans savoir quelle est sa forme.
// =============================================================================
#pragma once
#include <memory>
#include <optional>
#include "Position.h"

// Les deux formes de grille proposées.
enum class TypeTopologie { Plane, Torique };

class Topologie {
public:
    Topologie(int largeurGrille, int hauteurGrille);
    virtual ~Topologie() = default;

    // Méthode de classe (static) : crée la topologie qui correspond au type demandé.
    static std::shared_ptr<Topologie> creer(TypeTopologie type, int largeurGrille, int hauteurGrille);

    // std::optional<Position> contient soit une Position, soit rien.
    virtual std::optional<Position> resoudre(Position p, int dx, int dy) const = 0;

protected:
    int largeur;
    int hauteur;
};
