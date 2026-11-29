#pragma once
#include "IObservateur.h"

class Simulation;

// Observateur en mode graphique (SFML). Sans SFML installée, lancer() lève une erreur claire.
class InterfaceGraphique final : public IObservateur {
public:
    explicit InterfaceGraphique(int delaiMs);

    void surGeneration(const Grille& grille, int generation) override;

    // Ouvre la fenêtre et boucle jusqu'à sa fermeture (Espace = pause, + / - = délai).
    void lancer(Simulation& simulation);

    void basculerPause();
    void modifierDelai(int variation);
    int delaiMs() const;
    bool estEnPause() const;
    int generation() const;

private:
    int delaiMs_;
    bool pause_ = false;
    int generation_ = 0;
};
