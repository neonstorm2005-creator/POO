#include "InterfaceGraphique.h"
#include <algorithm>
#include <stdexcept>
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
constexpr int tailleCase = 10;

sf::Color couleurCellule(const Cellule& cellule) {
    if (cellule.estObstacle()) {
        return cellule.estVivante() ? sf::Color(200, 120, 40) : sf::Color(90, 60, 40);
    }
    return cellule.estVivante() ? sf::Color::White : sf::Color(25, 25, 25);
}

void dessiner(sf::RenderWindow& fenetre, const Grille& grille) {
    fenetre.clear(sf::Color::Black);
    sf::RectangleShape forme(sf::Vector2f(tailleCase - 1.0f, tailleCase - 1.0f));
    for (int y = 0; y < grille.hauteur(); ++y) {
        for (int x = 0; x < grille.largeur(); ++x) {
            forme.setPosition({
    static_cast<float>(x * tailleCase),
    static_cast<float>(y * tailleCase)});
            forme.setFillColor(couleurCellule(grille.getCellule({x, y})));
            fenetre.draw(forme);
        }
    }
    fenetre.display();
}

void traiterEvenement(const sf::Event& evenement,
                     sf::RenderWindow& fenetre,
                     InterfaceGraphique& interface) {
    if (evenement.is<sf::Event::Closed>()) {
        fenetre.close();
    } else if (const auto* touche =
                   evenement.getIf<sf::Event::KeyPressed>()) {
        if (touche->code == sf::Keyboard::Key::Space) {
            interface.basculerPause();
        } else if (touche->code == sf::Keyboard::Key::Add) {
            interface.modifierDelai(-10);
        } else if (touche->code == sf::Keyboard::Key::Subtract) {
            interface.modifierDelai(10);
        }
    }
}
}  // namespace

void InterfaceGraphique::lancer(Simulation& simulation) {
    const Grille& grille = simulation.getGrille();
    sf::RenderWindow fenetre(
    sf::VideoMode({
        static_cast<unsigned>(grille.largeur() * tailleCase),
        static_cast<unsigned>(grille.hauteur() * tailleCase)}),
    "Jeu de la vie");
    const auto tailleEcran = sf::VideoMode::getDesktopMode().size;
const auto tailleFenetre = fenetre.getSize();

const int positionX =
    (static_cast<int>(tailleEcran.x)
     - static_cast<int>(tailleFenetre.x)) / 2;

const int positionY =
    (static_cast<int>(tailleEcran.y)
     - static_cast<int>(tailleFenetre.y)) / 2;

fenetre.setPosition({positionX, positionY});
    sf::Clock horloge;

    while (fenetre.isOpen()) {
        while (const auto evenement = fenetre.pollEvent()) {
    traiterEvenement(*evenement, fenetre, *this);
    }
    if (!fenetre.isOpen()) {
        break;
    }
        if (!pause_ && horloge.getElapsedTime().asMilliseconds() >= delaiMs_) {
            simulation.iterer();
            horloge.restart();
            // TODO : arrêt automatique ou message quand simulation.estStable().
        }
        dessiner(fenetre, simulation.getGrille());
        // TODO : adapter la taille des cases aux grandes grilles, afficher la génération.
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

int InterfaceGraphique::generation() const {
    return generation_;
}
