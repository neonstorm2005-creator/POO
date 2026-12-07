// Tests : règles, motifs, bords, obstacles, stabilité, fichiers.
#include "Tests.h"
#include <iostream>
#include <memory>
#include "EtatObstacle.h"
#include "EtatVivant.h"
#include "LecteurGrille.h"
#include "RegleConway.h"
#include "Simulation.h"

// Fait tourner la simulation puis compare.
bool testerGrille(const Grille& initiale, const Grille& attendue, int iterations) {
    Simulation simulation(initiale, std::make_shared<RegleConway>());
    for (int i = 0; i < iterations; i++) {
        simulation.iterer();
    }
    return simulation.getGrille().sontIdentiques(attendue);
}

Grille creerGrille(const std::vector<std::string>& lignes, TypeTopologie type) {
    int hauteur = lignes.size();
    int largeur = lignes[0].size();
    Grille grille(largeur, hauteur, Topologie::creer(type, largeur, hauteur));
    for (int y = 0; y < hauteur; y++) {
        for (int x = 0; x < largeur; x++) {
            char c = lignes[y][x];
            if (c == '1') {
                grille.setCellule({x, y}, Cellule(EtatVivant::instance()));
            } else if (c == '2' || c == '3') {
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

int testerRegles() {
    TypeTopologie plane = TypeTopologie::Plane;
    int echecs = 0;
    echecs += afficherResultat("Cellule isolee qui meurt", testerGrille(creerGrille({"000", "010", "000"}, plane), creerGrille({"000", "000", "000"}, plane), 1));
    echecs += afficherResultat("Naissance avec 3 voisines", testerGrille(creerGrille({"110", "100", "000"}, plane), creerGrille({"110", "110", "000"}, plane), 1));
    echecs += afficherResultat("Survie avec 2 voisines", testerGrille(creerGrille({"100", "010", "001"}, plane), creerGrille({"000", "010", "000"}, plane), 1));
    echecs += afficherResultat("Mort par surpopulation (4 voisines)", testerGrille(creerGrille({"111", "110", "000"}, plane), creerGrille({"101", "101", "000"}, plane), 1));
    return echecs;
}

int testerMotifs() {
    TypeTopologie plane = TypeTopologie::Plane;
    Grille vertical = creerGrille({"00000", "00100", "00100", "00100", "00000"}, plane);
    Grille horizontal = creerGrille({"00000", "00000", "01110", "00000", "00000"}, plane);
    Grille planeur = creerGrille({"010000", "001000", "111000", "000000", "000000", "000000"}, plane);
    Grille planeurDecale = creerGrille({"000000", "001000", "000100", "011100", "000000", "000000"}, plane);
    int echecs = afficherResultat("Clignotant apres 1 iteration", testerGrille(vertical, horizontal, 1));
    echecs += afficherResultat("Clignotant apres 2 iterations", testerGrille(vertical, vertical, 2));
    echecs += afficherResultat("Planeur decale d'une case apres 4 iterations", testerGrille(planeur, planeurDecale, 4));
    return echecs;
}

int testerBords() {
    std::vector<std::string> colonneAuBord = {"00000", "10000", "10000", "10000", "00000"};
    Grille plane = creerGrille(colonneAuBord, TypeTopologie::Plane);
    Grille torique = creerGrille(colonneAuBord, TypeTopologie::Torique);
    Grille planeur = creerGrille({"01000", "00100", "11100", "00000", "00000"}, TypeTopologie::Torique);
    int echecs = afficherResultat("Bord plan : pas de voisine hors de la grille", testerGrille(plane, creerGrille({"00000", "00000", "11000", "00000", "00000"}, TypeTopologie::Plane), 1));
    echecs += afficherResultat("Bord torique : la colonne 0 touche la derniere", testerGrille(torique, creerGrille({"00000", "00000", "11001", "00000", "00000"}, TypeTopologie::Torique), 1));
    echecs += afficherResultat("Planeur revenu a sa place sur un tore 5x5 (20 iterations)", testerGrille(planeur, planeur, 20));
    return echecs;
}

int testerObstacles() {
    TypeTopologie plane = TypeTopologie::Plane;
    int echecs = afficherResultat("Obstacle mort qui ne nait pas avec 3 voisines", testerGrille(creerGrille({"110", "120", "000"}, plane), creerGrille({"110", "120", "000"}, plane), 1));
    echecs += afficherResultat("Obstacle vivant isole qui ne meurt pas", testerGrille(creerGrille({"000", "030", "000"}, plane), creerGrille({"000", "030", "000"}, plane), 5));
    echecs += afficherResultat("Obstacle vivant qui fait naitre une voisine", testerGrille(creerGrille({"300", "100", "100"}, plane), creerGrille({"300", "110", "000"}, plane), 1));
    return echecs;
}

int testerStabilite() {
    Simulation bloc(creerGrille({"0000", "0110", "0110", "0000"}, TypeTopologie::Plane), std::make_shared<RegleConway>());
    Simulation clignotant(creerGrille({"00000", "00100", "00100", "00100", "00000"}, TypeTopologie::Plane), std::make_shared<RegleConway>());
    bloc.iterer();
    clignotant.iterer();
    int echecs = afficherResultat("Bloc detecte comme stable", bloc.estStable());
    echecs += afficherResultat("Clignotant non detecte comme stable", !clignotant.estStable());
    return echecs;
}

int testerFichiers() {
    LecteurGrille lecteur;
    Grille sujet = lecteur.lire("examples/sujet.txt", TypeTopologie::Plane);
    bool bonneTaille = sujet.getHauteur() == 5 && sujet.getLargeur() == 10;
    int echecs = afficherResultat("Lecture de l'exemple du sujet (5 lignes, 10 colonnes)", bonneTaille && sujet.getCellule({2, 0}).estVivante());
    bool erreurDetectee = false;
    try {
        lecteur.lire("examples/fichier_absent.txt", TypeTopologie::Plane);
    } catch (const std::exception&) {
        erreurDetectee = true;
    }
    return echecs + afficherResultat("Fichier absent : une exception est levee", erreurDetectee);
}
