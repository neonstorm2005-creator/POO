#include "InterfaceGraphique.h"
#include <algorithm>
#include <stdexcept>
#include <string>
#include "Simulation.h"

#if __has_include(<SFML/Graphics.hpp>)
#include <SFML/Graphics.hpp>
#define JDV_AVEC_SFML 1
#endif

InterfaceGraphique::InterfaceGraphique(int delaiMs) : delaiMs_(std::clamp(delaiMs, 10, 1000)) {}

void InterfaceGraphique::surGeneration(const Grille&, int generation) {
    // Le dessin se fait dans la boucle de lancer() ; on retient seulement la génération.
    generation_ = generation;
}

#ifdef JDV_AVEC_SFML
namespace {
sf::Color couleurCellule(const Cellule& cellule) {
    if (cellule.estObstacle()) {
        return cellule.estVivante() ? sf::Color(200, 120, 40) : sf::Color(90, 60, 40);
    }
    return cellule.estVivante() ? sf::Color::White : sf::Color(25, 25, 25);
}

// Taille d'une case pour que la grille tienne dans 80 % de l'écran (entre 2 et 40 pixels).
int calculerTailleCase(const Grille& grille) {
    const auto ecran = sf::VideoMode::getDesktopMode().size;
    const int maxLargeur = static_cast<int>(ecran.x) * 8 / 10 / grille.largeur();
    const int maxHauteur = static_cast<int>(ecran.y) * 8 / 10 / grille.hauteur();
    return std::clamp(std::min(maxLargeur, maxHauteur), 2, 40);
}
}  // namespace

void InterfaceGraphique::dessiner(sf::RenderWindow& fenetre, const Grille& grille) const {
    fenetre.clear(sf::Color::Black);
    const float cote = static_cast<float>(tailleCase_ > 3 ? tailleCase_ - 1 : tailleCase_);
    sf::RectangleShape forme({cote, cote});
    for (int y = 0; y < grille.hauteur(); ++y) {
        for (int x = 0; x < grille.largeur(); ++x) {
            forme.setPosition({static_cast<float>(x * tailleCase_), static_cast<float>(y * tailleCase_)});
            forme.setFillColor(couleurCellule(grille.getCellule({x, y})));
            fenetre.draw(forme);
        }
    }
    fenetre.display();
}

void InterfaceGraphique::mettreAJourTitre(sf::RenderWindow& fenetre) const {
    std::string titre = "Jeu de la vie - génération " + std::to_string(generation_) + " - "
                        + std::to_string(delaiMs_) + " ms";
    if (stable_) {
        titre += " - stable";
    } else if (pause_) {
        titre += " - pause";
    }
    fenetre.setTitle(sf::String::fromUtf8(titre.begin(), titre.end()));
}

void InterfaceGraphique::traiterEvenement(const sf::Event& evenement, sf::RenderWindow& fenetre) {
    if (evenement.is<sf::Event::Closed>()) {
        fenetre.close();
    } else if (const auto* touche = evenement.getIf<sf::Event::KeyPressed>()) {
        using Touche = sf::Keyboard::Key;
        if (touche->code == Touche::Space) {
            basculerPause();
        } else if (touche->code == Touche::Add || touche->code == Touche::Equal) {
            modifierDelai(-10);  // plus rapide
        } else if (touche->code == Touche::Subtract || touche->code == Touche::Hyphen) {
            modifierDelai(10);  // plus lent
        }
    }
}

void InterfaceGraphique::lancer(Simulation& simulation) {
    const Grille& grille = simulation.getGrille();
    tailleCase_ = calculerTailleCase(grille);
    generation_ = simulation.getGeneration();
    sf::RenderWindow fenetre(sf::VideoMode({static_cast<unsigned>(grille.largeur() * tailleCase_),
                                            static_cast<unsigned>(grille.hauteur() * tailleCase_)}),
                             "Jeu de la vie");
    fenetre.setFramerateLimit(60);

    // Centre la fenêtre sur l'écran.
    const auto ecran = sf::VideoMode::getDesktopMode().size;
    const auto taille = fenetre.getSize();
    fenetre.setPosition({(static_cast<int>(ecran.x) - static_cast<int>(taille.x)) / 2,
                         (static_cast<int>(ecran.y) - static_cast<int>(taille.y)) / 2});
    mettreAJourTitre(fenetre);

    sf::Clock horloge;
    while (fenetre.isOpen()) {
        while (const auto evenement = fenetre.pollEvent()) {
            traiterEvenement(*evenement, fenetre);
            mettreAJourTitre(fenetre);
        }
        if (!fenetre.isOpen()) {
            break;
        }
        if (!pause_ && !stable_ && horloge.getElapsedTime().asMilliseconds() >= delaiMs_) {
            simulation.iterer();
            stable_ = simulation.estStable();  // arrêt automatique quand la grille n'évolue plus
            horloge.restart();
            mettreAJourTitre(fenetre);
        }
        dessiner(fenetre, simulation.getGrille());
    }
}
#else
void InterfaceGraphique::lancer(Simulation&) {
    throw std::runtime_error("SFML n'est pas installée : le mode --gui est indisponible");
}
#endif

void InterfaceGraphique::basculerPause() {
    pause_ = !pause_;
}

void InterfaceGraphique::modifierDelai(int variation) {
    delaiMs_ = std::clamp(delaiMs_ + variation, 10, 1000);
}

int InterfaceGraphique::delaiMs() const {
    return delaiMs_;
}

bool InterfaceGraphique::estEnPause() const {
    return pause_;
}

bool InterfaceGraphique::estStable() const {
    return stable_;
}

int InterfaceGraphique::generation() const {
    return generation_;
}
