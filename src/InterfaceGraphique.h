// =============================================================================
// InterfaceGraphique.h
// Observateur du mode graphique, avec SFML 3. C'est la seule classe qui
// utilise SFML : la logique du jeu n'en dépend pas.
//
// lancer() ouvre la fenêtre et répète, tant qu'elle est ouverte :
//   1. traiter les événements (Espace = pause, + / - = délai, fermeture,
//      P / C / B / V = poser un motif sous la souris : bonus 3) ;
//   2. appeler iterer() si on n'est pas en pause et que le délai est écoulé ;
//   3. dessiner la grille.
// Quand la grille n'évolue plus, la simulation se met en pause toute seule.
// =============================================================================
#pragma once
#include <SFML/Graphics.hpp>
#include "Grille.h"
#include "IObservateur.h"
#include "Position.h"

class Simulation;

class InterfaceGraphique : public IObservateur {
public:
    explicit InterfaceGraphique(int delai);

    void surGeneration(const Grille& grille, int numero) override;
    void lancer(Simulation& simulation);
    void basculerPause();
    void modifierDelai(int variation);

private:
    void ouvrirFenetre(const Grille& grille);
    void traiterEvenements(Simulation& simulation);
    void traiterTouche(sf::Keyboard::Key touche);
    void ajouterMotif(Simulation& simulation, char lettre);
    Position caseSousLaSouris(const Grille& grille) const;
    void avancer(Simulation& simulation, sf::Clock& horloge);
    void dessiner(const Grille& grille);
    void dessinerCellule(Position p, const Cellule& cellule, float cote);
    sf::Color couleurCellule(const Cellule& cellule) const;

    int delaiMs;  // temps entre deux générations, en millisecondes
    bool pause;
    int generation;
    sf::RenderWindow fenetre;
};
