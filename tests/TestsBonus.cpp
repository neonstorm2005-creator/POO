// =============================================================================
// TestsBonus.cpp
// Tests des bonus 3 (placement de motifs) et 4 (calcul en parallèle).
// =============================================================================
#include <memory>
#include <string>
#include <vector>
#include "Motif.h"
#include "RegleConway.h"
#include "Simulation.h"
#include "Tests.h"

// Grille vide (que des 0) de largeur x hauteur.
// static sur une fonction libre : elle n'est visible que dans ce fichier
// (c'est un utilitaire interne, il n'a pas sa place dans Tests.h).
// std::string(largeur, '0') crée une chaîne de "largeur" caractères '0',
// et le vector en contient "hauteur" copies.
static std::vector<std::string> lignesVides(int largeur, int hauteur) {
    return std::vector<std::string>(hauteur, std::string(largeur, '0'));
}

int testerPlacementMotifs() {
    TypeTopologie plane = TypeTopologie::Plane;
    // Cas normal : le planeur est posé en entier, décalé de (1, 1).
    Simulation vide(creerGrille(lignesVides(5, 5), plane), std::make_shared<RegleConway>());
    vide.placerMotif(Motif::planeur(), {1, 1});
    Grille planeur = creerGrille({"00000", "00100", "00010", "01110", "00000"}, plane);
    int echecs = afficherResultat("Motif : planeur pose en (1, 1)", vide.getGrille().sontIdentiques(planeur));
    // Cas limite : motif posé dans le coin, il doit être coupé sans lever d'exception.
    Simulation bord(creerGrille(lignesVides(3, 3), plane), std::make_shared<RegleConway>());
    bord.placerMotif(Motif::bloc(), {2, 2});  // 3 cases sur 4 sortent de la grille
    echecs += afficherResultat("Motif : les cases hors de la grille sont ignorees", bord.getGrille().sontIdentiques(creerGrille({"000", "000", "001"}, plane)));
    // Cas limite : le clignotant recouvre un obstacle mort en (0, 0), qui doit rester un obstacle.
    Simulation obstacle(creerGrille({"200", "000", "000"}, plane), std::make_shared<RegleConway>());
    obstacle.placerMotif(Motif::clignotant(), {0, 0});
    return echecs + afficherResultat("Motif : un obstacle n'est pas remplace", obstacle.getGrille().sontIdentiques(creerGrille({"211", "000", "000"}, plane)));
}

int testerParallelisation() {
    // 60 x 60 avec 10 clignotants verticaux : la grille est répartie entre plusieurs threads,
    // et les bandes coupent les clignotants. Après 1 itération, ils doivent tous être horizontaux.
    // Si le découpage en bandes était faux (ligne oubliée ou calculée deux fois,
    // lecture d'une case déjà modifiée...), au moins un clignotant serait abîmé.
    std::vector<std::string> depart = lignesVides(60, 60);
    std::vector<std::string> attendu = lignesVides(60, 60);
    for (int k = 0; k < 10; k++) {
        // k % 5 : 5 colonnes espacées de 10 cases ; k / 5 : 2 rangées espacées de 30 lignes.
        // Le "+ k" décale chaque clignotant d'une ligne de plus que le précédent,
        // pour qu'ils tombent à des endroits différents par rapport aux limites des bandes.
        int x = 5 + (k % 5) * 10, y = 10 + (k / 5) * 30 + k;
        // Affectation en chaîne : les trois cases reçoivent '1'.
        // Départ = 3 cases verticales centrées en (x, y), attendu = 3 cases horizontales.
        depart[y - 1][x] = depart[y][x] = depart[y + 1][x] = '1';
        attendu[y][x - 1] = attendu[y][x] = attendu[y][x + 1] = '1';
    }
    Grille grandeDepart = creerGrille(depart, TypeTopologie::Plane);
    int echecs = afficherResultat("Parallele : 10 clignotants sur une grille 60x60", testerGrille(grandeDepart, creerGrille(attendu, TypeTopologie::Plane), 1));
    // Après 2 itérations, chaque clignotant est revenu à la verticale : grille identique au départ.
    return echecs + afficherResultat("Parallele : retour a l'etat de depart apres 2 iterations", testerGrille(grandeDepart, grandeDepart, 2));
}
