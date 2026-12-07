// =============================================================================
// InterfaceGraphique.h
// Observateur du mode graphique, avec SFML 3. C'est la seule classe qui
// utilise SFML : la logique du jeu n'en dépend pas.
//
// lancer() ouvre la fenêtre et répète, tant qu'elle est ouverte :
//   1. traiter les événements (Espace = pause, + / - = délai, fermeture,
//      P / C / B / V = poser un motif sous la souris : bonus 3) ;
//   2. appeler iterer() si on n'est pas en pause et que le délai est écoulé ;
//   3. dessiner la grille.
// Quand la grille n'évolue plus, la simulation se met en pause toute seule.
//
// Remarque : on pourrait supprimer cette classe (et SFML) du projet, le mode
// console et les tests continueraient de compiler. C'est la preuve que la
// partie visuelle est bien découplée de la logique métier.
// =============================================================================
#pragma once
#include <SFML/Graphics.hpp>  // chevrons <> : bibliothèque externe installée sur le système
#include "Grille.h"
#include "IObservateur.h"
#include "Position.h"

// Déclaration anticipée : on ne reçoit la Simulation que par référence.
class Simulation;

class InterfaceGraphique : public IObservateur {
public:
    // delai = temps en millisecondes entre deux générations (contrôlable, cf. sujet).
    explicit InterfaceGraphique(int delai);

    // Appelée par la Simulation après chaque génération.
    void surGeneration(const Grille& grille, int numero) override;
    // Boucle principale de la fenêtre. La simulation est passée par référence
    // non const, car l'interface va la faire avancer (iterer, placerMotif).
    void lancer(Simulation& simulation);
    void basculerPause();
    void modifierDelai(int variation);

    // Les étapes de la boucle sont découpées en petites méthodes privées :
    // chacune fait une seule chose et se lit facilement.
private:
    // Crée la fenêtre à une taille adaptée à la grille et la centre à l'écran.
    void ouvrirFenetre(const Grille& grille);
    // Vide la file des événements (clavier, fermeture...) depuis la dernière image.
    void traiterEvenements(Simulation& simulation);
    // Touches "spéciales" : espace, plus, moins.
    void traiterTouche(sf::Keyboard::Key touche);
    // Bonus 3 : pose le motif associé à la lettre tapée.
    void ajouterMotif(Simulation& simulation, char lettre);
    // Convertit la position de la souris (pixels) en case de la grille.
    Position caseSousLaSouris(const Grille& grille) const;
    // Calcule une génération si le délai est écoulé. L'horloge est passée par
    // référence car on la remet à zéro après chaque génération.
    void avancer(Simulation& simulation, sf::Clock& horloge);
    // Redessine toute la grille.
    void dessiner(const Grille& grille);
    void dessinerCellule(Position p, const Cellule& cellule, float cote);
    // Choisit la couleur d'une case selon son état.
    sf::Color couleurCellule(const Cellule& cellule) const;

    int delaiMs;  // temps entre deux générations, en millisecondes
    bool pause;
    int generation;  // numéro affiché dans le titre de la fenêtre
    // La fenêtre est un attribut (composition) : elle est détruite, et donc
    // fermée proprement, en même temps que l'InterfaceGraphique.
    sf::RenderWindow fenetre;
};
