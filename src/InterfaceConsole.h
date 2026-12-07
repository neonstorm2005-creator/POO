// InterfaceConsole : affichage du mode console.
// Écrit chaque génération dans le dossier <nom>_out.
#pragma once
#include <string>
#include "EcrivainGrille.h"
#include "IObservateur.h"

class InterfaceConsole : public IObservateur {
public:
    InterfaceConsole(EcrivainGrille ecrivainGrille, std::string dossier);

    void surGeneration(const Grille& grille, int generation) override;

private:
    EcrivainGrille ecrivain;
    std::string dossierSortie;
};
