// =============================================================================
// Tests.cpp
// Tests unitaires du fonctionnement de base et des bonus 1 et 2.
// Chaque test suit la même idée : une grille de départ, une grille attendue,
// un nombre d'itérations, puis on compare.
// =============================================================================
#include "Tests.h"
#include <iostream>
#include <memory>
#include "EtatObstacle.h"
#include "EtatVivant.h"
#include "LecteurGrille.h"
#include "RegleConway.h"
#include "Simulation.h"

// La fonction de test demandée par le sujet : "paramétrée par la grille
// attendue et un nombre d'itérations".
bool testerGrille(const Grille& initiale, const Grille& attendue, int iterations) {
    // On utilise la vraie classe Simulation (sans observateur) : on teste donc
    // exactement le code qui tourne dans le programme.
    Simulation simulation(initiale, std::make_shared<RegleConway>());
    for (int i = 0; i < iterations; i++) {
        simulation.iterer();
    }
    return simulation.getGrille().sontIdentiques(attendue);
}

Grille creerGrille(const std::vector<std::string>& lignes, TypeTopologie type) {
    // Le nombre de lignes donne la hauteur, la longueur de la première ligne la largeur.
    // (size() renvoie un size_t, converti ici en int.)
    int hauteur = lignes.size();
    int largeur = lignes[0].size();
    Grille grille(largeur, hauteur, Topologie::creer(type, largeur, hauteur));
    for (int y = 0; y < hauteur; y++) {
        for (int x = 0; x < largeur; x++) {
            // lignes[y] est une chaîne, lignes[y][x] son x-ième caractère.
            char c = lignes[y][x];
            // Les cases à '0' ne sont pas touchées : elles sont déjà mortes à la création de la grille.
            if (c == '1') {
                grille.setCellule({x, y}, Cellule(EtatVivant::instance()));
            } else if (c == '2' || c == '3') {
                // c == '3' vaut true pour un obstacle vivant, false pour un obstacle mort.
                grille.setCellule({x, y}, Cellule(EtatObstacle::instance(c == '3')));
            }
        }
    }
    return grille;
}

int afficherResultat(const std::string& nom, bool reussi) {
    if (reussi) {
        std::cout << "[OK]     " << nom << "\n";
        return 0;
    }
    std::cout << "[ECHEC]  " << nom << "\n";
    return 1;
}

// Les 2 règles du sujet (naissance, survie) et les 2 façons de mourir (isolement, surpopulation).
int testerRegles() {
    TypeTopologie plane = TypeTopologie::Plane;
    int echecs = 0;
    // Chaque ligne : nom du test, grille de départ, grille attendue, nombre d'itérations.
    // Les "+=" cumulent les échecs (afficherResultat renvoie 0 ou 1).
    echecs += afficherResultat("Cellule isolee qui meurt", testerGrille(creerGrille({"000", "010", "000"}, plane), creerGrille({"000", "000", "000"}, plane), 1));
    // La case (1, 1) a 3 voisines vivantes, elle naît. Les 3 autres survivent (2 voisines chacune).
    echecs += afficherResultat("Naissance avec 3 voisines", testerGrille(creerGrille({"110", "100", "000"}, plane), creerGrille({"110", "110", "000"}, plane), 1));
    // Diagonale : la case du milieu a 2 voisines et survit, les extrémités n'en ont qu'une et meurent.
    echecs += afficherResultat("Survie avec 2 voisines", testerGrille(creerGrille({"100", "010", "001"}, plane), creerGrille({"000", "010", "000"}, plane), 1));
    echecs += afficherResultat("Mort par surpopulation (4 voisines)", testerGrille(creerGrille({"111", "110", "000"}, plane), creerGrille({"101", "101", "000"}, plane), 1));
    return echecs;
}

// Motifs connus dont on sait exactement ce qu'ils deviennent.
int testerMotifs() {
    TypeTopologie plane = TypeTopologie::Plane;
    Grille vertical = creerGrille({"00000", "00100", "00100", "00100", "00000"}, plane);
    Grille horizontal = creerGrille({"00000", "00000", "01110", "00000", "00000"}, plane);
    Grille planeur = creerGrille({"010000", "001000", "111000", "000000", "000000", "000000"}, plane);
    // Un planeur reprend sa forme toutes les 4 générations, décalé d'une case en diagonale (vers le bas à droite).
    Grille planeurDecale = creerGrille({"000000", "001000", "000100", "011100", "000000", "000000"}, plane);
    // Le clignotant a une période de 2 : il change à chaque génération et revient au départ après 2.
    int echecs = afficherResultat("Clignotant apres 1 iteration", testerGrille(vertical, horizontal, 1));
    echecs += afficherResultat("Clignotant apres 2 iterations", testerGrille(vertical, vertical, 2));
    echecs += afficherResultat("Planeur decale d'une case apres 4 iterations", testerGrille(planeur, planeurDecale, 4));
    return echecs;
}

// Bonus 1 : même grille de départ, résultat différent selon la topologie.
int testerBords() {
    // Un clignotant vertical collé au bord gauche (colonne 0).
    std::vector<std::string> colonneAuBord = {"00000", "10000", "10000", "10000", "00000"};
    Grille plane = creerGrille(colonneAuBord, TypeTopologie::Plane);
    Grille torique = creerGrille(colonneAuBord, TypeTopologie::Torique);
    Grille planeur = creerGrille({"01000", "00100", "11100", "00000", "00000"}, TypeTopologie::Torique);
    // En plan, la moitié gauche du clignotant n'existe pas : seules 2 cases apparaissent.
    int echecs = afficherResultat("Bord plan : pas de voisine hors de la grille", testerGrille(plane, creerGrille({"00000", "00000", "11000", "00000", "00000"}, TypeTopologie::Plane), 1));
    // En torique, la colonne 4 est voisine de la colonne 0 : le clignotant devient horizontal "à cheval" sur le bord.
    echecs += afficherResultat("Bord torique : la colonne 0 touche la derniere", testerGrille(torique, creerGrille({"00000", "00000", "11001", "00000", "00000"}, TypeTopologie::Torique), 1));
    // 20 itérations = 5 décalages d'une case : sur un tore de 5 x 5, le planeur fait le tour complet et revient au départ.
    echecs += afficherResultat("Planeur revenu a sa place sur un tore 5x5 (20 iterations)", testerGrille(planeur, planeur, 20));
    return echecs;
}

// Bonus 2 : les obstacles ne changent jamais, mais un obstacle vivant compte comme voisin.
int testerObstacles() {
    TypeTopologie plane = TypeTopologie::Plane;
    // La case du '2' a 3 voisines vivantes : une cellule normale naîtrait, l'obstacle mort reste mort.
    int echecs = afficherResultat("Obstacle mort qui ne nait pas avec 3 voisines", testerGrille(creerGrille({"110", "120", "000"}, plane), creerGrille({"110", "120", "000"}, plane), 1));
    // Une cellule vivante seule mourrait ; l'obstacle vivant tient même après 5 itérations.
    echecs += afficherResultat("Obstacle vivant isole qui ne meurt pas", testerGrille(creerGrille({"000", "030", "000"}, plane), creerGrille({"000", "030", "000"}, plane), 5));
    // L'obstacle vivant en (0,0) fournit la 3e voisine nécessaire à la naissance en (1,1).
    echecs += afficherResultat("Obstacle vivant qui fait naitre une voisine", testerGrille(creerGrille({"300", "100", "100"}, plane), creerGrille({"300", "110", "000"}, plane), 1));
    return echecs;
}

// Vérifie la condition d'arrêt "l'automate n'évolue plus".
int testerStabilite() {
    // Le bloc 2 x 2 ne bouge jamais (stable), le clignotant oscille (jamais stable).
    Simulation bloc(creerGrille({"0000", "0110", "0110", "0000"}, TypeTopologie::Plane), std::make_shared<RegleConway>());
    Simulation clignotant(creerGrille({"00000", "00100", "00100", "00100", "00000"}, TypeTopologie::Plane), std::make_shared<RegleConway>());
    // Une itération est nécessaire : estStable() renvoie toujours false à la génération 0.
    bloc.iterer();
    clignotant.iterer();
    int echecs = afficherResultat("Bloc detecte comme stable", bloc.estStable());
    echecs += afficherResultat("Clignotant non detecte comme stable", !clignotant.estStable());
    return echecs;
}

// Lecture de fichiers : un cas valide (l'exemple du sujet) et un cas d'erreur.
int testerFichiers() {
    LecteurGrille lecteur;
    // Chemin relatif : il faut lancer les tests depuis la racine du projet (c'est ce que fait make test).
    Grille sujet = lecteur.lire("examples/sujet.txt", TypeTopologie::Plane);
    bool bonneTaille = sujet.getHauteur() == 5 && sujet.getLargeur() == 10;
    // Dans l'exemple du sujet, la première ligne est "0 0 1 0 ..." : la case (2, 0) est vivante.
    int echecs = afficherResultat("Lecture de l'exemple du sujet (5 lignes, 10 colonnes)", bonneTaille && sujet.getCellule({2, 0}).estVivante());
    // Test de robustesse : un fichier inexistant doit lever une exception, pas planter.
    bool erreurDetectee = false;
    try {
        lecteur.lire("examples/fichier_absent.txt", TypeTopologie::Plane);
    } catch (const std::exception&) {
        // Pas besoin de nommer l'exception : on veut juste savoir qu'elle a été levée.
        erreurDetectee = true;
    }
    return echecs + afficherResultat("Fichier absent : une exception est levee", erreurDetectee);
}
