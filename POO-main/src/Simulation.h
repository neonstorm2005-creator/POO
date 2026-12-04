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
#include "Motif.h"
#include "Position.h"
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

    // Bonus 3 : rend vivantes les cases du motif, à partir de la case "origine" (coin en haut à gauche).
    // Les cases qui sortent de la grille et les obstacles ne sont pas modifiés.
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
