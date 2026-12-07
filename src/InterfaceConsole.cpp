// InterfaceConsole : fait écrire chaque génération.
#include "InterfaceConsole.h"

InterfaceConsole::InterfaceConsole(EcrivainGrille ecrivainGrille, std::string dossier)
    : ecrivain(ecrivainGrille), dossierSortie(dossier) {}

void InterfaceConsole::surGeneration(const Grille& grille, int generation) {
    ecrivain.ecrire(grille, dossierSortie, generation);
}
