// =============================================================================
// Simulation.cpp
// Le cœur du jeu : avancer d'une génération, détecter la stabilité,
// prévenir les observateurs et poser des motifs.
// =============================================================================
#include "Simulation.h"
#include <utility>  // std::swap
#include "EtatVivant.h"

// Le tampon est une copie de la grille de départ : il a donc la même taille et la même topologie.
// generation(0) : au départ, aucune génération n'a été calculée.
Simulation::Simulation(Grille grilleInitiale, std::shared_ptr<RegleDeVie> regleDeVie)
    : grille(grilleInitiale), tampon(grilleInitiale), regle(regleDeVie), generation(0) {}

void Simulation::iterer() {
    // *regle : on "déréférence" le shared_ptr pour obtenir l'objet RegleDeVie,
    // car calculerSuivante attend une référence et pas un pointeur.
    grille.calculerSuivante(*regle, tampon);
    // std::swap échange le contenu des deux grilles. Pour les vector qu'elles
    // contiennent, c'est un échange de pointeurs internes : aucune cellule
    // n'est recopiée, l'opération est quasi instantanée.
    std::swap(grille, tampon);  // echanger(grille, tampon) dans le diagramme de séquence
    generation++;
    // On prévient chaque observateur. La Simulation ne sait pas qui ils sont
    // réellement : elle appelle juste surGeneration() (polymorphisme).
    for (IObservateur* observateur : observateurs) {
        observateur->surGeneration(grille, generation);
    }
}

bool Simulation::estStable() const {
    // Au départ, le tampon est une simple copie de la grille : les comparer
    // dirait "stable" à tort. On attend donc d'avoir calculé au moins une génération.
    if (generation == 0) {
        return false;  // aucune génération n'a encore été calculée
    }
    // Après l'échange dans iterer(), tampon = génération précédente.
    // Si les deux sont identiques, la grille n'évoluera plus jamais.
    // (Un oscillateur comme le clignotant n'est pas considéré comme stable :
    // il change à chaque génération. On s'arrête alors au nombre d'itérations max.)
    return grille.sontIdentiques(tampon);
}

void Simulation::ajouterObservateur(IObservateur* observateur) {
    observateurs.push_back(observateur);
}

void Simulation::placerMotif(const Motif& motif, Position origine) {
    for (Position caseMotif : motif.getCellules()) {
        // Les cases du motif sont relatives à son coin : on les décale de l'origine.
        Position cible{origine.x + caseMotif.x, origine.y + caseMotif.y};
        // On vérifie les bornes ici plutôt que de laisser setCellule lever une
        // exception : un motif posé près du bord est simplement coupé.
        bool dansLaGrille = cible.x >= 0 && cible.y >= 0 && cible.x < grille.getLargeur() && cible.y < grille.getHauteur();
        // && est évalué de gauche à droite : getCellule n'est appelé que si la
        // case est bien dans la grille.
        if (dansLaGrille && !grille.getCellule(cible).estObstacle()) {
            grille.setCellule(cible, Cellule(EtatVivant::instance()));
        }
    }
}

const Grille& Simulation::getGrille() const {
    return grille;
}

int Simulation::getGeneration() const {
    return generation;
}
