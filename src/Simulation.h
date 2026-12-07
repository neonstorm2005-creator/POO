// Simulation : fait avancer le jeu d'une génération.
// "grille" contient la génération actuelle.
// "tampon" reçoit la suivante, puis on les échange.
#pragma once
#include <memory>
#include <vector>
#include "Grille.h"
#include "IObservateur.h"
#include "Motif.h"
#include "Position.h"
#include "RegleDeVie.h"

class Simulation {
public:
    Simulation(Grille grilleInitiale, std::shared_ptr<RegleDeVie> regleDeVie);

    // Calcule, échange, puis prévient les observateurs.
    void iterer();

    // Vrai si la grille n'a pas changé.
    bool estStable() const;

    // L'observateur doit rester en vie pendant la simulation.
    void ajouterObservateur(IObservateur* observateur);

    // Rend vivantes les cases du motif (bonus 3).
    // Ignore les cases hors grille et les obstacles.
    void placerMotif(const Motif& motif, Position origine);

    const Grille& getGrille() const;
    int getGeneration() const;

private:
    Grille grille;
    Grille tampon;
    std::shared_ptr<RegleDeVie> regle;
    int generation;
    std::vector<IObservateur*> observateurs;
};
