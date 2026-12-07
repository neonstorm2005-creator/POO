// =============================================================================
// IObservateur.h
// Interface (patron Observer) : un observateur est prévenu par la Simulation
// à chaque nouvelle génération. La Simulation ne connaît que cette interface :
// elle ne sait pas si elle parle à la console ou à la fenêtre graphique.
//
// Le "I" devant le nom est une convention pour dire "Interface". En C++ il
// n'existe pas de mot-clé interface comme en Java : on écrit une classe qui
// ne contient que des méthodes virtuelles pures (et un destructeur virtuel).
//
// Côté SOLID, c'est l'inversion des dépendances (le "D") : la Simulation
// (logique métier) dépend d'une abstraction, et ce sont les interfaces
// console / graphique qui s'y branchent. Le métier ne dépend jamais de SFML.
// =============================================================================
#pragma once

// Simple déclaration anticipée : on ne manipule la Grille que par référence.
class Grille;

class IObservateur {
public:
    // Destructeur virtuel, comme dans toute classe de base polymorphe.
    virtual ~IObservateur() = default;

    // Appelée par la Simulation après chaque génération calculée.
    // La grille est passée en référence constante : l'observateur peut la lire
    // (pour l'afficher ou l'écrire) mais pas la modifier.
    virtual void surGeneration(const Grille& grille, int generation) = 0;
};
