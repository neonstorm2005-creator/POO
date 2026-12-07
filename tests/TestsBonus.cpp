// TestsBonus : tests des bonus 3 (motifs) et 4 (threads).
#include <memory>
#include <string>
#include <vector>
#include "Motif.h"
#include "RegleConway.h"
#include "Simulation.h"
#include "Tests.h"

// Lignes d'une grille vide.
static std::vector<std::string> lignesVides(int largeur, int hauteur) {
    return std::vector<std::string>(hauteur, std::string(largeur, '0'));
}

int testerPlacementMotifs() {
    TypeTopologie plane = TypeTopologie::Plane;
    Simulation vide(creerGrille(lignesVides(5, 5), plane), std::make_shared<RegleConway>());
    vide.placerMotif(Motif::planeur(), {1, 1});
    Grille planeur = creerGrille({"00000", "00100", "00010", "01110", "00000"}, plane);
    int echecs = afficherResultat("Motif : planeur pose en (1, 1)", vide.getGrille().sontIdentiques(planeur));
    Simulation bord(creerGrille(lignesVides(3, 3), plane), std::make_shared<RegleConway>());
    bord.placerMotif(Motif::bloc(), {2, 2});  // 3 cases sur 4 sortent
    echecs += afficherResultat("Motif : les cases hors de la grille sont ignorees", bord.getGrille().sontIdentiques(creerGrille({"000", "000", "001"}, plane)));
    Simulation obstacle(creerGrille({"200", "000", "000"}, plane), std::make_shared<RegleConway>());
    obstacle.placerMotif(Motif::clignotant(), {0, 0});
    return echecs + afficherResultat("Motif : un obstacle n'est pas remplace", obstacle.getGrille().sontIdentiques(creerGrille({"211", "000", "000"}, plane)));
}

int testerParallelisation() {
    // 10 clignotants sur une grande grille partagée entre les threads.
    // Après 1 itération, ils doivent être horizontaux.
    std::vector<std::string> depart = lignesVides(60, 60);
    std::vector<std::string> attendu = lignesVides(60, 60);
    for (int k = 0; k < 10; k++) {
        int x = 5 + (k % 5) * 10, y = 10 + (k / 5) * 30 + k;
        depart[y - 1][x] = depart[y][x] = depart[y + 1][x] = '1';
        attendu[y][x - 1] = attendu[y][x] = attendu[y][x + 1] = '1';
    }
    Grille grandeDepart = creerGrille(depart, TypeTopologie::Plane);
    int echecs = afficherResultat("Parallele : 10 clignotants sur une grille 60x60", testerGrille(grandeDepart, creerGrille(attendu, TypeTopologie::Plane), 1));
    return echecs + afficherResultat("Parallele : retour a l'etat de depart apres 2 iterations", testerGrille(grandeDepart, grandeDepart, 2));
}
