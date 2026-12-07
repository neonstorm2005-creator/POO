// =============================================================================
// TopologiePlane.cpp
// =============================================================================
#include "TopologiePlane.h"

// ": Topologie(...)" : on appelle le constructeur de la classe mère dans la
// liste d'initialisation, c'est lui qui remplit largeur et hauteur.
TopologiePlane::TopologiePlane(int largeurGrille, int hauteurGrille) : Topologie(largeurGrille, hauteurGrille) {}

std::optional<Position> TopologiePlane::resoudre(Position p, int dx, int dy) const {
    Position voisine = {p.x + dx, p.y + dy};
    // largeur et hauteur sont accessibles car "protected" dans Topologie.
    if (voisine.x < 0 || voisine.x >= largeur || voisine.y < 0 || voisine.y >= hauteur) {
        return std::nullopt;  // la voisine serait hors de la grille
    }
    // La Position est automatiquement emballée dans un optional "plein".
    return voisine;
}
