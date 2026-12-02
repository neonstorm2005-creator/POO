#pragma once
#include <memory>
#include <vector>
#include "Grille.h"
#include "IObservateur.h"

class RegleDeVie;

// Moteur de simulation : fait évoluer la grille et prévient les observateurs.
// Double tampon : grille_ est la génération courante, tampon_ reçoit la suivante.
class Simulation {
public:
    Simulation(Grille grille, std::shared_ptr<const RegleDeVie> regle);

    void iterer();
    // Vrai si la dernière génération est identique à la précédente.
    bool estStable() const;

    // Les observateurs ne sont pas possédés par la simulation (agrégation).
    void ajouterObservateur(IObservateur* observateur);

    const Grille& getGrille() const;
    int getGeneration() const;

private:
    // Échange la grille courante et le tampon (double tampon).
    void echanger();
    // Prévient chaque observateur de la nouvelle génération.
    void notifier() const;

    Grille grille_;
    Grille tampon_;
    std::shared_ptr<const RegleDeVie> regle_;
    int generation_ = 0;
    std::vector<IObservateur*> observateurs_;
};
