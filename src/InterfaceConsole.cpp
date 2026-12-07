// =============================================================================
// InterfaceConsole.cpp
// =============================================================================
#include "InterfaceConsole.h"

// Liste d'initialisation : les deux attributs sont construits directement à
// partir des paramètres.
InterfaceConsole::InterfaceConsole(EcrivainGrille ecrivainGrille, std::string dossier)
    : ecrivain(ecrivainGrille), dossierSortie(dossier) {}

// Appelée automatiquement par Simulation::iterer() à chaque génération.
// Toute la mise en forme du fichier est déléguée à l'écrivain.
void InterfaceConsole::surGeneration(const Grille& grille, int generation) {
    ecrivain.ecrire(grille, dossierSortie, generation);
}
