#include "Simulation.h"
#include <utility>

// Le tampon est une copie de la grille de départ : il a donc la même taille et la même topologie.
Simulation::Simulation(Grille grilleInitiale, std::shared_ptr<RegleDeVie> regleDeVie)
    : grille(grilleInitiale), tampon(grilleInitiale), regle(regleDeVie), generation(0) {}

void Simulation::iterer() {
    grille.calculerSuivante(*regle, tampon);
    std::swap(grille, tampon);  // echanger(grille, tampon) dans le diagramme de séquence
    generation++;
    for (IObservateur* observateur : observateurs) {
        observateur->surGeneration(grille, generation);
    }
}

bool Simulation::estStable() const {
    if (generation == 0) {
        return false;  // aucune génération n'a encore été calculée
    }
    return grille.sontIdentiques(tampon);
}

void Simulation::ajouterObservateur(IObservateur* observateur) {
    observateurs.push_back(observateur);
}

const Grille& Simulation::getGrille() const {
    return grille;
}

int Simulation::getGeneration() const {
    return generation;
}
