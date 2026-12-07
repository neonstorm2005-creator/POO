// Topologie : classe abstraite pour la forme de la grille.
// Donne la voisine d'une case, ou rien si elle n'existe pas.
#pragma once
#include <memory>
#include <optional>
#include "Position.h"

// Les deux formes possibles.
enum class TypeTopologie { Plane, Torique };

class Topologie {
public:
    Topologie(int largeurGrille, int hauteurGrille);
    virtual ~Topologie() = default;

    // Crée la topologie du type demandé.
    static std::shared_ptr<Topologie> creer(TypeTopologie type, int largeurGrille, int hauteurGrille);

    // Voisine de p décalée de (dx, dy), ou rien.
    virtual std::optional<Position> resoudre(Position p, int dx, int dy) const = 0;

protected:
    int largeur;
    int hauteur;
};
