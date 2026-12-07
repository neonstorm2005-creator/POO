// Topologie : crée la bonne forme de grille.
#include "Topologie.h"
#include "TopologiePlane.h"
#include "TopologieTorique.h"

Topologie::Topologie(int largeurGrille, int hauteurGrille) : largeur(largeurGrille), hauteur(hauteurGrille) {}

std::shared_ptr<Topologie> Topologie::creer(TypeTopologie type, int largeurGrille, int hauteurGrille) {
    if (type == TypeTopologie::Torique) {
        return std::make_shared<TopologieTorique>(largeurGrille, hauteurGrille);
    }
    return std::make_shared<TopologiePlane>(largeurGrille, hauteurGrille);
}
