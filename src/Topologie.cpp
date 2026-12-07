// =============================================================================
// Topologie.cpp
// Constructeur commun et méthode de fabrique.
// =============================================================================
#include "Topologie.h"
// Les classes filles ne sont incluses qu'ici, dans le .cpp : seul creer() a
// besoin de les connaître. Le reste du code ne voit que Topologie.
#include "TopologiePlane.h"
#include "TopologieTorique.h"

Topologie::Topologie(int largeurGrille, int hauteurGrille) : largeur(largeurGrille), hauteur(hauteurGrille) {}

// Le mot-clé static n'est pas répété ici : il n'apparaît que dans la déclaration (.h).
std::shared_ptr<Topologie> Topologie::creer(TypeTopologie type, int largeurGrille, int hauteurGrille) {
    // make_shared<TopologieTorique> renvoie un shared_ptr<TopologieTorique>,
    // converti automatiquement en shared_ptr<Topologie> (la classe mère).
    if (type == TypeTopologie::Torique) {
        return std::make_shared<TopologieTorique>(largeurGrille, hauteurGrille);
    }
    // Par défaut (et dans le cas Plane) : grille plane, comme dans le sujet de base.
    return std::make_shared<TopologiePlane>(largeurGrille, hauteurGrille);
}
