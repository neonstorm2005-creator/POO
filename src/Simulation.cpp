#include "Simulation.h"
#include <utility>

Simulation::Simulation(Grille grille, std::shared_ptr<const RegleDeVie> regle)
    : grille_(std::move(grille)), tampon_(grille_), regle_(std::move(regle)) {}

void Simulation::iterer() {
    grille_.calculerSuivante(*regle_, tampon_);
    echanger();
    ++generation_;
    notifier();
}

bool Simulation::estStable() const {
    // Après un échange, tampon_ contient la génération précédente.
    return generation_ > 0 && grille_.sontIdentiques(tampon_);
}

void Simulation::ajouterObservateur(IObservateur* observateur) {
    if (observateur != nullptr) {
        observateurs_.push_back(observateur);
    }
}

const Grille& Simulation::getGrille() const {
    return grille_;
}

int Simulation::getGeneration() const {
    return generation_;
}

void Simulation::echanger() {
    std::swap(grille_, tampon_);
}

void Simulation::notifier() const {
    for (IObservateur* observateur : observateurs_) {
        observateur->surGeneration(grille_, generation_);
    }
}
