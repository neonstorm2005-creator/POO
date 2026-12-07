// Simulation : avance d'une génération et prévient les observateurs.
#include "Simulation.h"
#include <utility>
#include "EtatVivant.h"

// Le tampon est une copie de la grille de départ.
Simulation::Simulation(Grille grilleInitiale, std::shared_ptr<RegleDeVie> regleDeVie)
    : grille(grilleInitiale), tampon(grilleInitiale), regle(regleDeVie), generation(0) {}

void Simulation::iterer() {
    grille.calculerSuivante(*regle, tampon);
    std::swap(grille, tampon);  // la nouvelle génération devient la grille
    generation++;
    for (IObservateur* observateur : observateurs) {
        observateur->surGeneration(grille, generation);
    }
}

bool Simulation::estStable() const {
    if (generation == 0) {
        return false;  // rien n'a encore été calculé
    }
    return grille.sontIdentiques(tampon);  // le tampon garde l'ancienne génération
}

void Simulation::ajouterObservateur(IObservateur* observateur) {
    observateurs.push_back(observateur);
}

void Simulation::placerMotif(const Motif& motif, Position origine) {
    for (Position caseMotif : motif.getCellules()) {
        Position cible{origine.x + caseMotif.x, origine.y + caseMotif.y};
        bool dansLaGrille = cible.x >= 0 && cible.y >= 0 && cible.x < grille.getLargeur() && cible.y < grille.getHauteur();
        if (dansLaGrille && !grille.getCellule(cible).estObstacle()) {
            grille.setCellule(cible, Cellule(EtatVivant::instance()));
        }
    }
}

const Grille& Simulation::getGrille() const {
    return grille;
}

int Simulation::getGeneration() const {
    return generation;
}
