// =============================================================================
// InterfaceConsole.h
// Observateur du mode console : à chaque génération, il demande à
// EcrivainGrille d'écrire la grille dans le dossier <nom_du_fichier>_out.
// =============================================================================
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
