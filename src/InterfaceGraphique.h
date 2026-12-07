// InterfaceGraphique : fenêtre du mode graphique.
// Seule classe qui utilise SFML.
// Boucle : touches, génération suivante, dessin.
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
