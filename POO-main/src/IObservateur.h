// =============================================================================
// IObservateur.h
// Interface (patron Observer) : un observateur est prévenu par la Simulation
// à chaque nouvelle génération. La Simulation ne connaît que cette interface :
// elle ne sait pas si elle parle à la console ou à la fenêtre graphique.
// =============================================================================
#pragma once

class Grille;

class IObservateur {
public:
    virtual ~IObservateur() = default;

    virtual void surGeneration(const Grille& grille, int generation) = 0;
};
