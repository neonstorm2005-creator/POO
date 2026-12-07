// =============================================================================
// InterfaceGraphique.cpp
// Affichage SFML 3 : boucle de la fenêtre, clavier, souris et dessin.
// Le code d'exemple fourni avec le sujet a été réorganisé ici en classe,
// avec une méthode par étape.
// =============================================================================
#include "InterfaceGraphique.h"
#include <algorithm>  // std::clamp, std::max
#include <string>     // std::to_string
#include "Motif.h"
#include "Simulation.h"

// La fenêtre n'est pas ouverte ici, seulement dans lancer() : à la
// construction, on ne connaît pas encore la taille de la grille.
InterfaceGraphique::InterfaceGraphique(int delai) : delaiMs(delai), pause(false), generation(0) {}

void InterfaceGraphique::surGeneration(const Grille& /*grille*/, int numero) {
    // Le dessin est fait dans la boucle de lancer() : ici on met juste à jour le titre.
    // (Le paramètre grille est donc inutilisé, d'où son nom en commentaire.)
    generation = numero;
    fenetre.setTitle("Jeu de la vie - generation " + std::to_string(generation));
}

void InterfaceGraphique::lancer(Simulation& simulation) {
    ouvrirFenetre(simulation.getGrille());
    sf::Clock horloge;  // chronomètre : temps écoulé depuis la dernière génération
    // Boucle de jeu classique : événements -> mise à jour -> dessin.
    // Elle tourne environ 60 fois par seconde (voir setFramerateLimit), mais
    // une génération n'est calculée que lorsque le délai est écoulé.
    while (fenetre.isOpen()) {
        traiterEvenements(simulation);
        avancer(simulation, horloge);
        if (fenetre.isOpen()) {  // la fenêtre a peut-être été fermée pendant traiterEvenements()
            dessiner(simulation.getGrille());
        }
    }
}

void InterfaceGraphique::basculerPause() {
    // L'opérateur ! inverse le booléen : en pause -> reprise, et inversement.
    pause = !pause;
}

void InterfaceGraphique::modifierDelai(int variation) {
    // std::clamp(valeur, min, max) "coince" la valeur entre les deux bornes (C++17).
    // Ça évite un délai négatif ou ridiculement long à force d'appuyer.
    delaiMs = std::clamp(delaiMs + variation, 10, 2000);  // le délai reste entre 10 ms et 2 s
}

void InterfaceGraphique::ouvrirFenetre(const Grille& grille) {
    // Côté d'une case en pixels : la grille tient dans environ 700 pixels (au moins 2 pixels par case).
    // On divise par la plus grande dimension pour que toute la grille rentre.
    // Division entière : le résultat est arrondi vers le bas.
    int cote = std::max(2, 700 / std::max(grille.getLargeur(), grille.getHauteur()));
    int largeurPixels = cote * grille.getLargeur();
    int hauteurPixels = cote * grille.getHauteur();
    // sf::VideoMode attend des dimensions non signées, d'où les static_cast<unsigned int>.
    // Les accolades {..., ...} construisent le sf::Vector2u attendu par VideoMode (SFML 3).
    fenetre.create(sf::VideoMode({static_cast<unsigned int>(largeurPixels), static_cast<unsigned int>(hauteurPixels)}), "Jeu de la vie - generation 0");
    fenetre.setFramerateLimit(60);  // 60 images par seconde suffisent
    sf::Vector2u ecran = sf::VideoMode::getDesktopMode().size;  // centre la fenêtre sur l'écran
    // (taille écran - taille fenêtre) / 2 = marge à gauche et en haut.
    // On repasse en int car le résultat peut être négatif si la fenêtre est plus grande que l'écran.
    fenetre.setPosition({(static_cast<int>(ecran.x) - largeurPixels) / 2, (static_cast<int>(ecran.y) - hauteurPixels) / 2});
}

void InterfaceGraphique::traiterEvenements(Simulation& simulation) {
    // pollEvent() renvoie le prochain événement, ou rien quand il n'y en a plus.
    // En SFML 3 il renvoie un std::optional<sf::Event> : la boucle while s'arrête
    // dès que l'optional est vide (il est alors converti en false).
    while (const std::optional<sf::Event> evenement = fenetre.pollEvent()) {
        // is<T>() : vrai si l'événement est de ce type.
        if (evenement->is<sf::Event::Closed>()) {
            fenetre.close();
        // getIf<T>() : renvoie un pointeur vers l'événement s'il est de ce type,
        // sinon nullptr. On déclare la variable directement dans le if :
        // elle n'existe que si le test est vrai.
        } else if (const sf::Event::KeyPressed* touche = evenement->getIf<sf::Event::KeyPressed>()) {
            traiterTouche(touche->code);
        } else if (const sf::Event::TextEntered* texte = evenement->getIf<sf::Event::TextEntered>()) {
            // TextEntered donne le caractère réellement tapé (en tenant compte
            // de la disposition du clavier, AZERTY ou QWERTY), pratique pour les lettres.
            ajouterMotif(simulation, static_cast<char>(texte->unicode));  // lettre tapée au clavier
        }
    }
}

void InterfaceGraphique::traiterTouche(sf::Keyboard::Key touche) {
    // sf::Keyboard::Key est une enum class : on doit écrire le nom complet
    // (sf::Keyboard::Key::Space) pour désigner une valeur.
    if (touche == sf::Keyboard::Key::Space) {
        basculerPause();
    // Add / Subtract = touches + et - du pavé numérique ;
    // Equal / Hyphen = touches = et - du clavier principal (pour les portables sans pavé).
    } else if (touche == sf::Keyboard::Key::Add || touche == sf::Keyboard::Key::Equal) {
        modifierDelai(-10);  // touche + : plus rapide
    } else if (touche == sf::Keyboard::Key::Subtract || touche == sf::Keyboard::Key::Hyphen) {
        modifierDelai(10);  // touche - : plus lent
    }
}

void InterfaceGraphique::ajouterMotif(Simulation& simulation, char lettre) {
    std::optional<Motif> motif = Motif::pourLettre(lettre);
    // Un optional s'utilise directement comme un booléen dans un if.
    if (motif) {  // vide si la touche ne correspond à aucun motif
        // *motif donne accès au Motif contenu dans l'optional (comme un pointeur).
        // L'interface ne modifie pas la grille elle-même : elle demande à la
        // Simulation, qui reste seule responsable de ses données.
        simulation.placerMotif(*motif, caseSousLaSouris(simulation.getGrille()));
    }
}

Position InterfaceGraphique::caseSousLaSouris(const Grille& grille) const {
    sf::Vector2i souris = sf::Mouse::getPosition(fenetre);  // position en pixels dans la fenêtre
    // Taille d'une case en pixels, recalculée à partir de la taille réelle de
    // la fenêtre (elle a pu être redimensionnée par l'utilisateur).
    float cote = static_cast<float>(fenetre.getSize().x) / grille.getLargeur();
    // std::clamp garde la case dans la grille, même si la souris est en dehors de la fenêtre.
    // pixels / taille d'une case = numéro de la case ; le static_cast<int> tronque la partie décimale.
    int x = std::clamp(static_cast<int>(souris.x / cote), 0, grille.getLargeur() - 1);
    int y = std::clamp(static_cast<int>(souris.y / cote), 0, grille.getHauteur() - 1);
    // Le type de retour étant Position, {x, y} suffit pour la construire.
    return {x, y};
}

void InterfaceGraphique::avancer(Simulation& simulation, sf::Clock& horloge) {
    // "Retour anticipé" : on sort tout de suite si on n'a rien à faire, ce qui
    // évite d'imbriquer tout le reste de la fonction dans un if.
    if (pause || horloge.getElapsedTime().asMilliseconds() < delaiMs) {
        return;  // en pause, ou délai pas encore écoulé
    }
    simulation.iterer();
    horloge.restart();
    if (simulation.estStable()) {
        pause = true;  // la grille n'évolue plus : la simulation s'arrête
        fenetre.setTitle("Jeu de la vie - stable a la generation " + std::to_string(generation));
    }
}

void InterfaceGraphique::dessiner(const Grille& grille) {
    float cote = static_cast<float>(fenetre.getSize().x) / grille.getLargeur();
    // Principe du double buffering de SFML : on efface, on dessine tout dans
    // un tampon caché, puis display() affiche l'image d'un coup (pas de scintillement).
    fenetre.clear(sf::Color::Black);
    for (int y = 0; y < grille.getHauteur(); y++) {
        for (int x = 0; x < grille.getLargeur(); x++) {
            dessinerCellule({x, y}, grille.getCellule({x, y}), cote);
        }
    }
    fenetre.display();
}

void InterfaceGraphique::dessinerCellule(Position p, const Cellule& cellule, float cote) {
    sf::RectangleShape carre({cote - 1, cote - 1});  // -1 : on laisse une ligne noire entre les cases
    // Position en pixels = numéro de case * taille d'une case.
    // p.x est un int, mais multiplié par un float le résultat est un float.
    carre.setPosition({p.x * cote, p.y * cote});
    carre.setFillColor(couleurCellule(cellule));
    fenetre.draw(carre);
}

sf::Color InterfaceGraphique::couleurCellule(const Cellule& cellule) const {
    // Même ordre de tests que EcrivainGrille::valeurCellule : du cas le plus précis au plus général.
    // sf::Color(r, g, b) : rouge, vert, bleu, chacun entre 0 et 255.
    if (cellule.estObstacle() && cellule.estVivante()) {
        return sf::Color(230, 140, 40);  // obstacle vivant : orange
    }
    if (cellule.estObstacle()) {
        return sf::Color(110, 70, 40);  // obstacle mort : marron
    }
    if (cellule.estVivante()) {
        return sf::Color::White;
    }
    return sf::Color(40, 40, 40);  // cellule morte : gris foncé
}
