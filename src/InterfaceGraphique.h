#pragma once
#include "IObservateur.h"

class Simulation;
namespace sf {
class RenderWindow;
class Event;
}

// Observateur en mode graphique (SFML). Sans SFML installée, lancer() lève une erreur claire.
// Touches : Espace = pause, + = plus rapide, - = plus lent. La simulation s'arrête seule
// quand la grille est stable ; la fenêtre reste ouverte sur la dernière génération.
class InterfaceGraphique final : public IObservateur {
public:
    explicit InterfaceGraphique(int delaiMs);

    void surGeneration(const Grille& grille, int generation) override;

    // Ouvre la fenêtre et boucle jusqu'à sa fermeture.
    void lancer(Simulation& simulation);

    void basculerPause();
    void modifierDelai(int variation);
    int delaiMs() const;
    bool estEnPause() const;
    bool estStable() const;
    int generation() const;

private:
    void traiterEvenement(const sf::Event& evenement, sf::RenderWindow& fenetre);
    void dessiner(sf::RenderWindow& fenetre, const Grille& grille) const;
    void mettreAJourTitre(sf::RenderWindow& fenetre) const;

    int delaiMs_;
    bool pause_ = false;
    bool stable_ = false;
    int generation_ = 0;
    int tailleCase_ = 10;
};
