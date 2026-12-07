// =============================================================================
// InterfaceConsole.h
// Observateur du mode console : à chaque génération, il demande à
// EcrivainGrille d'écrire la grille dans le dossier <nom_du_fichier>_out.
//
// Elle ne fait que faire le lien entre la Simulation (qui la prévient) et
// l'EcrivainGrille (qui sait écrire un fichier) : chacun son rôle.
// =============================================================================
#pragma once
#include <string>
#include "EcrivainGrille.h"
#include "IObservateur.h"

// InterfaceConsole hérite de IObservateur : elle peut donc être ajoutée à la
// Simulation comme n'importe quel observateur.
class InterfaceConsole : public IObservateur {
public:
    // L'écrivain et le dossier sont fournis par Application au moment de la création.
    InterfaceConsole(EcrivainGrille ecrivainGrille, std::string dossier);

    // override : implémentation de la méthode virtuelle pure de IObservateur.
    void surGeneration(const Grille& grille, int generation) override;

private:
    // Composition : l'InterfaceConsole possède son propre EcrivainGrille
    // (un objet, pas un pointeur) ; il vit et meurt avec elle.
    EcrivainGrille ecrivain;
    std::string dossierSortie;
};
