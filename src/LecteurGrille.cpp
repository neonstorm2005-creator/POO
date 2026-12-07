// =============================================================================
// LecteurGrille.cpp
// Lecture du fichier d'entrée, avec des vérifications à chaque étape : on
// préfère s'arrêter avec un message clair plutôt que de lancer une
// simulation sur une grille à moitié lue.
// =============================================================================
#include "LecteurGrille.h"
#include <stdexcept>
#include "EtatMort.h"
#include "EtatObstacle.h"
#include "EtatVivant.h"

Grille LecteurGrille::lire(const std::string& chemin, TypeTopologie type) const {
    // Ouvre le fichier en lecture. Le flux se ferme tout seul à la fin de la
    // fonction, même si une exception est levée (RAII).
    std::ifstream fichier(chemin);
    if (!fichier) {
        throw std::runtime_error("impossible d'ouvrir le fichier " + chemin);
    }
    // On initialise à 0 par prudence : une variable locale non initialisée
    // contient une valeur aléatoire en C++.
    int largeur = 0;
    int hauteur = 0;
    lireTaille(fichier, largeur, hauteur);
    // Topologie::creer (méthode de fabrique) choisit la bonne classe concrète
    // à partir du type : le lecteur n'a pas besoin de connaître TopologiePlane ou TopologieTorique.
    Grille grille(largeur, hauteur, Topologie::creer(type, largeur, hauteur));
    lireCellules(fichier, grille);
    // On renvoie la grille par valeur : le compilateur l'optimise (pas de copie inutile).
    return grille;
}

void LecteurGrille::lireTaille(std::ifstream& fichier, int& largeur, int& hauteur) const {
    // Le sujet donne d'abord le nombre de lignes (hauteur), puis le nombre de colonnes (largeur).
    // L'opérateur >> lit le prochain nombre en sautant les espaces et les retours à la ligne.
    fichier >> hauteur >> largeur;
    // fail() est vrai si la lecture a échoué (lettre au lieu d'un nombre, fichier vide...).
    // On refuse aussi les tailles nulles ou négatives, qui n'ont pas de sens.
    if (fichier.fail() || hauteur <= 0 || largeur <= 0) {
        throw std::runtime_error("première ligne invalide (attendu : lignes colonnes)");
    }
}

void LecteurGrille::lireCellules(std::ifstream& fichier, Grille& grille) const {
    // On lit les valeurs dans le même ordre que dans le fichier : ligne par
    // ligne (y), et dans chaque ligne de gauche à droite (x).
    for (int y = 0; y < grille.getHauteur(); y++) {
        for (int x = 0; x < grille.getLargeur(); x++) {
            grille.setCellule({x, y}, Cellule(lireEtat(fichier, x, y)));
        }
    }
    // Une fois toutes les cases lues, on essaie de lire une valeur de plus.
    // Si ça marche, c'est que le fichier est plus grand que la taille annoncée :
    // on le signale au lieu d'ignorer silencieusement la fin.
    int valeurEnTrop = 0;
    if (fichier >> valeurEnTrop) {
        throw std::runtime_error("le fichier contient plus de valeurs que la taille annoncée");
    }
}

EtatPtr LecteurGrille::lireEtat(std::ifstream& fichier, int x, int y) const {
    // -1 : valeur volontairement invalide au départ.
    int valeur = -1;
    // (fichier >> valeur) renvoie le flux, qui vaut false si la lecture a échoué.
    // On vérifie donc en une ligne : valeur présente, numérique, et entre 0 et 3.
    if (!(fichier >> valeur) || valeur < 0 || valeur > 3) {
        // y + 2 : +1 car on compte les lignes à partir de 1 pour l'utilisateur,
        // et encore +1 pour la première ligne du fichier (celle de la taille).
        throw std::runtime_error("valeur manquante ou invalide ligne " + std::to_string(y + 2) + ", colonne " + std::to_string(x + 1));
    }
    // Chaque chiffre est traduit en état partagé : aucune allocation par cellule.
    // Pas besoin de "break" : chaque case se termine par un return.
    switch (valeur) {
        case 1: return EtatVivant::instance();
        case 2: return EtatObstacle::instance(false);
        case 3: return EtatObstacle::instance(true);
        default: return EtatMort::instance();  // il ne reste que 0 (déjà vérifié au-dessus)
    }
}
