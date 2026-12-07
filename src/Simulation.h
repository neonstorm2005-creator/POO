// =============================================================================
// Simulation.h
// Fait évoluer la grille d'une génération à chaque appel de iterer().
//
// Double tampon : "grille" contient la génération courante et "tampon" reçoit
// la suivante, puis on échange les deux. Après l'échange, "tampon" contient la
// génération précédente : on peut donc savoir si la grille a changé (estStable).
//
// Pourquoi deux grilles ? Toutes les cellules doivent évoluer "en même temps".
// Si on modifiait la grille sur place, une case déjà mise à jour fausserait le
// comptage des voisines des cases suivantes. Avec deux grilles, on lit
// toujours l'ancienne et on écrit toujours dans la nouvelle. Et comme on les
// réutilise d'une génération à l'autre, il n'y a aucune allocation par tour.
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
    // La grille est reçue par valeur (la Simulation en garde sa propre copie)
    // et la règle sous forme de shared_ptr vers la classe abstraite : on peut
    // donc lui donner n'importe quelle sous-classe de RegleDeVie.
    Simulation(Grille grilleInitiale, std::shared_ptr<RegleDeVie> regleDeVie);

    // Calcule la génération suivante, échange grille et tampon, puis prévient les observateurs.
    void iterer();

    // Vrai si la dernière génération calculée est identique à la précédente.
    bool estStable() const;

    // L'observateur n'appartient pas à la simulation (agrégation) : il doit rester en vie pendant la simulation.
    // On utilise donc un pointeur "brut" (IObservateur*) qui sert juste à
    // désigner l'objet, et pas un pointeur intelligent qui le posséderait.
    void ajouterObservateur(IObservateur* observateur);

    // Bonus 3 : rend vivantes les cases du motif, à partir de la case "origine" (coin en haut à gauche).
    // Les cases qui sortent de la grille et les obstacles ne sont pas modifiés.
    void placerMotif(const Motif& motif, Position origine);

    // Référence constante : on donne accès à la grille en lecture seule, sans la copier.
    // Personne à l'extérieur ne peut la modifier sans passer par la Simulation.
    const Grille& getGrille() const;
    int getGeneration() const;

private:
    Grille grille;   // génération courante (celle qu'on affiche)
    Grille tampon;   // génération suivante en cours de calcul / précédente après l'échange
    std::shared_ptr<RegleDeVie> regle;
    int generation;  // nombre de générations calculées depuis le départ
    // Liste des observateurs à prévenir à chaque génération (console, fenêtre...).
    std::vector<IObservateur*> observateurs;
};
