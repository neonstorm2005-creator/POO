#include "Topologie.h"
#include "TopologiePlane.h"
#include "TopologieTorique.h"

Topologie::Topologie(int largeur, int hauteur) : largeur_(largeur), hauteur_(hauteur) {}

std::shared_ptr<const Topologie> Topologie::creer(TypeTopologie type, int largeur, int hauteur) {
    if (type == TypeTopologie::Torique) {
        return std::make_shared<const TopologieTorique>(largeur, hauteur);
    }
    return std::make_shared<const TopologiePlane>(largeur, hauteur);
}

int Topologie::largeur() const {
    return largeur_;
}

int Topologie::hauteur() const {
    return hauteur_;
}
