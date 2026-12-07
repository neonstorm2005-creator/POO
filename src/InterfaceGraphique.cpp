// InterfaceGraphique : fenêtre SFML, touches et dessin.
#include "InterfaceGraphique.h"
#include <algorithm>
#include <string>
#include "Motif.h"
#include "Simulation.h"

InterfaceGraphique::InterfaceGraphique(int delai) : delaiMs(delai), pause(false), generation(0) {}

void InterfaceGraphique::surGeneration(const Grille& /*grille*/, int numero) {
    // Met à jour le titre. Le dessin se fait dans lancer().
    generation = numero;
    fenetre.setTitle("Jeu de la vie - generation " + std::to_string(generation));
}

void InterfaceGraphique::lancer(Simulation& simulation) {
    ouvrirFenetre(simulation.getGrille());
    sf::Clock horloge;  // temps depuis la dernière génération
    while (fenetre.isOpen()) {
        traiterEvenements(simulation);
        avancer(simulation, horloge);
        if (fenetre.isOpen()) {  // la fenêtre a pu être fermée
            dessiner(simulation.getGrille());
        }
    }
}

void InterfaceGraphique::basculerPause() {
    pause = !pause;
}

void InterfaceGraphique::modifierDelai(int variation) {
    delaiMs = std::clamp(delaiMs + variation, 10, 2000);  // entre 10 ms et 2 secondes
}

void InterfaceGraphique::ouvrirFenetre(const Grille& grille) {
    // Taille d'une case : la grille tient dans environ 700 pixels.
    int cote = std::max(2, 700 / std::max(grille.getLargeur(), grille.getHauteur()));
    int largeurPixels = cote * grille.getLargeur();
    int hauteurPixels = cote * grille.getHauteur();
    fenetre.create(sf::VideoMode({static_cast<unsigned int>(largeurPixels), static_cast<unsigned int>(hauteurPixels)}), "Jeu de la vie - generation 0");
    fenetre.setFramerateLimit(60);  // 60 images par seconde
    sf::Vector2u ecran = sf::VideoMode::getDesktopMode().size;  // centre la fenêtre
    fenetre.setPosition({(static_cast<int>(ecran.x) - largeurPixels) / 2, (static_cast<int>(ecran.y) - hauteurPixels) / 2});
}

void InterfaceGraphique::traiterEvenements(Simulation& simulation) {
    // Traite tous les événements en attente.
    while (const std::optional<sf::Event> evenement = fenetre.pollEvent()) {
        if (evenement->is<sf::Event::Closed>()) {
            fenetre.close();
        } else if (const sf::Event::KeyPressed* touche = evenement->getIf<sf::Event::KeyPressed>()) {
            traiterTouche(touche->code);
        } else if (const sf::Event::TextEntered* texte = evenement->getIf<sf::Event::TextEntered>()) {
            ajouterMotif(simulation, static_cast<char>(texte->unicode));  // lettre tapée
        }
    }
}

void InterfaceGraphique::traiterTouche(sf::Keyboard::Key touche) {
    if (touche == sf::Keyboard::Key::Space) {
        basculerPause();
    } else if (touche == sf::Keyboard::Key::Add || touche == sf::Keyboard::Key::Equal) {
        modifierDelai(-10);  // plus rapide
    } else if (touche == sf::Keyboard::Key::Subtract || touche == sf::Keyboard::Key::Hyphen) {
        modifierDelai(10);  // plus lent
    }
}

void InterfaceGraphique::ajouterMotif(Simulation& simulation, char lettre) {
    std::optional<Motif> motif = Motif::pourLettre(lettre);
    if (motif) {  // vide si la touche ne correspond à aucun motif
        simulation.placerMotif(*motif, caseSousLaSouris(simulation.getGrille()));
    }
}

Position InterfaceGraphique::caseSousLaSouris(const Grille& grille) const {
    sf::Vector2i souris = sf::Mouse::getPosition(fenetre);  // position en pixels
    float cote = static_cast<float>(fenetre.getSize().x) / grille.getLargeur();
    // Garde la case dans la grille.
    int x = std::clamp(static_cast<int>(souris.x / cote), 0, grille.getLargeur() - 1);
    int y = std::clamp(static_cast<int>(souris.y / cote), 0, grille.getHauteur() - 1);
    return {x, y};
}

void InterfaceGraphique::avancer(Simulation& simulation, sf::Clock& horloge) {
    if (pause || horloge.getElapsedTime().asMilliseconds() < delaiMs) {
        return;  // en pause ou trop tôt
    }
    simulation.iterer();
    horloge.restart();
    if (simulation.estStable()) {
        pause = true;  // la grille ne change plus
        fenetre.setTitle("Jeu de la vie - stable a la generation " + std::to_string(generation));
    }
}

void InterfaceGraphique::dessiner(const Grille& grille) {
    float cote = static_cast<float>(fenetre.getSize().x) / grille.getLargeur();
    fenetre.clear(sf::Color::Black);
    for (int y = 0; y < grille.getHauteur(); y++) {
        for (int x = 0; x < grille.getLargeur(); x++) {
            dessinerCellule({x, y}, grille.getCellule({x, y}), cote);
        }
    }
    fenetre.display();
}

void InterfaceGraphique::dessinerCellule(Position p, const Cellule& cellule, float cote) {
    sf::RectangleShape carre({cote - 1, cote - 1});  // laisse une ligne noire entre les cases
    carre.setPosition({p.x * cote, p.y * cote});
    carre.setFillColor(couleurCellule(cellule));
    fenetre.draw(carre);
}

sf::Color InterfaceGraphique::couleurCellule(const Cellule& cellule) const {
    if (cellule.estObstacle() && cellule.estVivante()) {
        return sf::Color(230, 140, 40);  // obstacle vivant : orange
    }
    if (cellule.estObstacle()) {
        return sf::Color(110, 70, 40);  // obstacle mort : marron
    }
    if (cellule.estVivante()) {
        return sf::Color::White;
    }
    return sf::Color(40, 40, 40);  // morte : gris foncé
}
