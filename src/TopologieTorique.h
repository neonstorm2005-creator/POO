// =============================================================================
// TopologieTorique.h
// Grille torique (bonus) : les bords sont reliés.
// La colonne 0 est voisine de la colonne largeur - 1, et la ligne 0 de la
// ligne hauteur - 1 : une voisine existe donc toujours.
//
// On peut l'imaginer comme un écran de jeu vidéo à l'ancienne : un planeur
// qui sort par la droite réapparaît à gauche, et pareil en haut / en bas.
// =============================================================================
#pragma once
#include "Topologie.h"

class TopologieTorique : public Topologie {
public:
    TopologieTorique(int largeurGrille, int hauteurGrille);

    // Même signature que dans Topologie, mais ne renvoie jamais nullopt.
    std::optional<Position> resoudre(Position p, int dx, int dy) const override;
};
