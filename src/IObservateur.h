// IObservateur : interface prévenue à chaque génération.
// La simulation ne sait pas si c'est la console ou la fenêtre.
#pragma once

class Grille;

class IObservateur {
public:
    virtual ~IObservateur() = default;

    virtual void surGeneration(const Grille& grille, int generation) = 0;
};
