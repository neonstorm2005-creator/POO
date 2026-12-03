// =============================================================================
// Simulation.h
// Fait évoluer la grille d'une génération à chaque appel de iterer().
//
// Double tampon : "grille" contient la génération courante et "tampon" reçoit
// la suivante, puis on échange les deux. Après l'échange, "tampon" contient la
// génération précédente : on peut donc savoir si la grille a changé (estStable).
// =============================================================================
#pragma once
#include <memory>
#include <vector>
#include "Grille.h"
#include "IObservateur.h"
#include "RegleDeVie.h"

class Simulation {
public:
    Simulation(Grille grilleInitiale, std::shared_ptr<RegleDeVie> regleDeVie);

    // Calcule la génération suivante, échange grille et tampon, puis prévient les observateurs.
    void iterer();

    // Vrai si la dernière génération calculée est identique à la précédente.
    bool estStable() const;

    // L'observateur n'appartient pas à la simulation (agrégation) : il doit rester en vie pendant la simulation.
    void ajouterObservateur(IObservateur* observateur);

    const Grille& getGrille() const;
    int getGeneration() const;

private:
    Grille grille;
    Grille tampon;
    std::shared_ptr<RegleDeVie> regle;
    int generation;
    std::vector<IObservateur*> observateurs;
};
