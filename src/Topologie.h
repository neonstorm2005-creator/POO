#pragma once
#include <memory>
#include <optional>
#include "Position.h"

// Choix de la topologie à la création de la grille.
enum class TypeTopologie { Plane, Torique };

// Topologie du plateau (Strategy) : donne la case voisine de p dans la direction (dx, dy).
class Topologie {
public:
    Topologie(int largeur, int hauteur);
    virtual ~Topologie() = default;

    // Fabrique : construit la topologie demandée pour une grille largeur x hauteur.
    static std::shared_ptr<const Topologie> creer(TypeTopologie type, int largeur, int hauteur);

    // Renvoie la case (p.x + dx, p.y + dy), ou rien si elle n'existe pas.
    virtual std::optional<Position> resoudre(Position p, int dx, int dy) const = 0;

    int largeur() const;
    int hauteur() const;

protected:
    int largeur_;
    int hauteur_;
};
