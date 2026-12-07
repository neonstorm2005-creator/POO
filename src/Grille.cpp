// =============================================================================
// Grille.cpp
// Accès aux cellules, comptage des voisines et calcul (parallèle) de la
// génération suivante.
// =============================================================================
#include "Grille.h"
#include <algorithm>  // std::min, std::max
#include <stdexcept>  // std::out_of_range
#include <thread>     // std::thread (bonus 4)
#include "RegleDeVie.h"

// cellules(largeurGrille * hauteurGrille) : crée le vector avec ce nombre de
// cases, chacune construite avec Cellule() -> toutes mortes au départ.
// Les attributs sont initialisés dans l'ordre où ils sont déclarés dans le .h,
// c'est pourquoi la liste suit le même ordre (largeur, hauteur, cellules, topologie).
Grille::Grille(int largeurGrille, int hauteurGrille, std::shared_ptr<Topologie> topologieGrille)
    : largeur(largeurGrille), hauteur(hauteurGrille), cellules(largeurGrille * hauteurGrille), topologie(topologieGrille) {}

int Grille::getLargeur() const {
    return largeur;
}

int Grille::getHauteur() const {
    return hauteur;
}

Cellule Grille::getCellule(Position p) const {
    // On vérifie les bornes nous-mêmes : l'opérateur [] du vector ne le fait
    // pas, et lire en dehors donnerait n'importe quoi (voire un plantage).
    if (p.x < 0 || p.x >= largeur || p.y < 0 || p.y >= hauteur) {
        throw std::out_of_range("Position en dehors de la grille");
    }
    // Conversion (x, y) -> indice dans le tableau à plat.
    return cellules[p.y * largeur + p.x];
}

void Grille::setCellule(Position p, Cellule cellule) {
    // Même garde que pour getCellule : une écriture hors limites corromprait la mémoire.
    if (p.x < 0 || p.x >= largeur || p.y < 0 || p.y >= hauteur) {
        throw std::out_of_range("Position en dehors de la grille");
    }
    cellules[p.y * largeur + p.x] = cellule;
}

int Grille::nombreVoisinesVivantes(Position p) const {
    int nombre = 0;
    // Deux boucles de -1 à 1 : on parcourt le carré 3 x 3 centré sur p.
    //   (-1,-1) (0,-1) (1,-1)
    //   (-1, 0)   p    (1, 0)
    //   (-1, 1) (0, 1) (1, 1)
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            // La grille ne sait pas gérer les bords elle-même : elle demande à
            // la topologie. Plane -> nullopt si on sort ; torique -> on "fait le
            // tour". Grille n'a donc aucun if sur le type de topologie.
            std::optional<Position> voisine = topologie->resoudre(p, dx, dy);
            // (dx, dy) = (0, 0) est la cellule elle-même : ce n'est pas une voisine.
            // has_value() est testé AVANT value() : grâce au && on n'accède
            // jamais à un optional vide (ce qui lèverait une exception).
            if ((dx != 0 || dy != 0) && voisine.has_value() && getCellule(voisine.value()).estVivante()) {
                nombre++;
            }
        }
    }
    return nombre;
}

void Grille::calculerSuivante(const RegleDeVie& regle, Grille& destination) const {
    // Bonus 4 : on découpe la grille en bandes de lignes, une par thread (un thread par cœur du processeur).
    // Chaque thread écrit des cases différentes de destination : les threads ne se gênent pas.
    // Et comme ils ne font que LIRE la grille actuelle (méthode const), il n'y
    // a pas besoin de mutex : aucune donnée n'est à la fois lue et écrite.
    //
    // hardware_concurrency() peut renvoyer 0 s'il ne sait pas : le max(1, ...)
    // garantit au moins un thread. Le min(hauteur, ...) évite d'avoir plus de
    // threads que de lignes (une grille de 3 lignes n'a pas besoin de 8 threads).
    // static_cast<int> : conversion explicite, car hardware_concurrency() renvoie un unsigned.
    int nombreThreads = std::max(1, std::min(hauteur, static_cast<int>(std::thread::hardware_concurrency())));
    // Astuce classique : (a + b - 1) / b donne a / b arrondi au supérieur avec
    // des entiers. Ex. 10 lignes, 4 threads -> 13 / 4 = 3 lignes par bande.
    int lignesParBande = (hauteur + nombreThreads - 1) / nombreThreads;  // division arrondie au-dessus
    std::vector<std::thread> threads;
    for (int debut = 0; debut < hauteur; debut += lignesParBande) {
        // La dernière bande peut être plus courte : min() évite de dépasser la hauteur.
        int fin = std::min(debut + lignesParBande, hauteur);
        // emplace_back construit le thread directement dans le vector.
        // Le thread exécute une lambda (fonction anonyme). Entre [] on liste
        // ce qu'elle "capture" :
        //   - this : pour pouvoir appeler calculerLignes() sur cette grille ;
        //   - &regle, &destination : par référence, pour ne pas les copier ;
        //   - debut, fin : par valeur, car ces variables changent à chaque tour
        //     de boucle (une référence pointerait vers une valeur modifiée).
        threads.emplace_back([this, &regle, &destination, debut, fin]() { calculerLignes(regle, destination, debut, fin); });
    }
    // join() bloque jusqu'à la fin du thread. Il est indispensable : un
    // std::thread détruit sans join() fait planter le programme (std::terminate),
    // et surtout on doit être sûr que tout est calculé avant de continuer.
    for (std::thread& thread : threads) {
        thread.join();  // on attend que chaque thread ait fini sa bande
    }
}

void Grille::calculerLignes(const RegleDeVie& regle, Grille& destination, int debut, int fin) const {
    for (int y = debut; y < fin; y++) {
        for (int x = 0; x < largeur; x++) {
            Cellule cellule = getCellule({x, y});
            int voisines = 0;
            if (!cellule.estObstacle()) {  // un obstacle garde son état : inutile de compter ses voisines
                voisines = nombreVoisinesVivantes({x, y});
            }
            // On lit dans "this" (génération t) et on écrit dans "destination"
            // (génération t+1) : le résultat ne dépend pas de l'ordre de parcours.
            destination.setCellule({x, y}, cellule.evoluer(regle, voisines));
        }
    }
}

bool Grille::sontIdentiques(const Grille& autre) const {
    // Des grilles de tailles différentes ne peuvent pas être identiques,
    // et ça évite de lire en dehors de autre.cellules juste en dessous.
    if (largeur != autre.largeur || hauteur != autre.hauteur) {
        return false;
    }
    // On peut lire autre.cellules directement (attribut privé) : en C++,
    // private s'applique à la classe, pas à l'objet. Une Grille peut donc
    // accéder aux attributs privés d'une autre Grille.
    // size_t : type non signé utilisé pour les tailles, comme ce que renvoie size().
    for (size_t i = 0; i < cellules.size(); i++) {
        // Deux cellules sont identiques si elles sont toutes les deux vivantes (ou mortes)
        // et toutes les deux obstacles (ou non).
        if (cellules[i].estVivante() != autre.cellules[i].estVivante() || cellules[i].estObstacle() != autre.cellules[i].estObstacle()) {
            return false;  // on s'arrête dès la première différence
        }
    }
    return true;
}
