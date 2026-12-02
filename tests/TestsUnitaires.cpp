#include "TestsUnitaires.h"
#include <iostream>
#include <memory>
#include <stdexcept>
#include "../src/EtatMort.h"
#include "../src/EtatObstacle.h"
#include "../src/EtatVivant.h"
#include "../src/RegleConway.h"
#include "../src/Simulation.h"

bool TestsUnitaires::verifier(const Grille& initiale, const Grille& attendue, int n) const {
    Simulation simulation(initiale, std::make_shared<RegleConway>());
    for (int i = 0; i < n; ++i) {
        simulation.iterer();
    }
    return simulation.getGrille().sontIdentiques(attendue);
}

Grille TestsUnitaires::grilleDepuis(const std::vector<std::string>& lignes, TypeTopologie type) {
    const int hauteur = static_cast<int>(lignes.size());
    const int largeur = hauteur > 0 ? static_cast<int>(lignes[0].size()) : 0;
    Grille grille(largeur, hauteur, Topologie::creer(type, largeur, hauteur));
    for (int y = 0; y < hauteur; ++y) {
        if (static_cast<int>(lignes[y].size()) != largeur) {
            throw std::invalid_argument("Lignes de longueurs différentes dans un cas de test");
        }
        for (int x = 0; x < largeur; ++x) {
            switch (lignes[y][x]) {
                case '0': grille.setCellule({x, y}, Cellule(EtatMort::instance())); break;
                case '1': grille.setCellule({x, y}, Cellule(EtatVivant::instance())); break;
                case '2': grille.setCellule({x, y}, Cellule(EtatObstacle::instance(false))); break;
                case '3': grille.setCellule({x, y}, Cellule(EtatObstacle::instance(true))); break;
                default: throw std::invalid_argument("Caractère inconnu dans un cas de test");
            }
        }
    }
    return grille;
}

int TestsUnitaires::lancerTous() const {
    struct Cas {
        std::string nom;
        std::vector<std::string> initiale;
        std::vector<std::string> attendue;
        int iterations;
        TypeTopologie type;
    };

    const std::vector<std::string> blinkerVertical = {"00000", "00100", "00100", "00100", "00000"};
    const std::vector<std::string> blinkerHorizontal = {"00000", "00000", "01110", "00000", "00000"};
    const std::vector<std::string> planeur = {
        "0100000000", "0010000000", "1110000000", "0000000000", "0000000000",
        "0000000000", "0000000000", "0000000000", "0000000000", "0000000000"};
    const std::vector<std::string> planeurDecale = {
        "0000000000", "0010000000", "0001000000", "0111000000", "0000000000",
        "0000000000", "0000000000", "0000000000", "0000000000", "0000000000"};
    const std::vector<std::string> planeurTore = {"01000", "00100", "11100", "00000", "00000"};

    const std::vector<Cas> cas = {
        {"Cellule isolée qui meurt", {"000", "010", "000"}, {"000", "000", "000"}, 1, TypeTopologie::Plane},
        {"Naissance avec 3 voisines", {"110", "100", "000"}, {"110", "110", "000"}, 1, TypeTopologie::Plane},
        {"Bloc stable après 10 itérations", {"0000", "0110", "0110", "0000"}, {"0000", "0110", "0110", "0000"}, 10,
         TypeTopologie::Plane},
        {"Clignotant après 1 itération", blinkerVertical, blinkerHorizontal, 1, TypeTopologie::Plane},
        {"Clignotant après 2 itérations", blinkerVertical, blinkerVertical, 2, TypeTopologie::Plane},
        {"Planeur décalé après 4 itérations", planeur, planeurDecale, 4, TypeTopologie::Plane},
        {"Planeur revenu au départ sur un tore 5x5 (20 itérations)", planeurTore, planeurTore, 20,
         TypeTopologie::Torique},
        {"Bord plan : les cases hors grille n'existent pas", {"00000", "10000", "10000", "10000", "00000"},
         {"00000", "00000", "11000", "00000", "00000"}, 1, TypeTopologie::Plane},
        {"Bord torique : la colonne 0 touche la dernière", {"00000", "10000", "10000", "10000", "00000"},
         {"00000", "00000", "11001", "00000", "00000"}, 1, TypeTopologie::Torique},
        {"Obstacle mort qui ne naît pas avec 3 voisines", {"110", "120", "000"}, {"110", "120", "000"}, 1,
         TypeTopologie::Plane},
        {"Obstacle vivant qui ne meurt pas, isolé", {"000", "030", "000"}, {"000", "030", "000"}, 5,
         TypeTopologie::Plane},
    };

    int echecs = 0;
    for (const Cas& c : cas) {
        const bool reussi = verifier(grilleDepuis(c.initiale, c.type), grilleDepuis(c.attendue, c.type), c.iterations);
        std::cout << (reussi ? "[ OK ]    " : "[ ÉCHEC ] ") << c.nom << '\n';
        if (!reussi) {
            ++echecs;
        }
    }

    // Détection de la stabilité, utilisée pour arrêter la simulation.
    Simulation bloc(grilleDepuis({"0000", "0110", "0110", "0000"}), std::make_shared<RegleConway>());
    bloc.iterer();
    const bool stableOk = bloc.estStable();
    Simulation clignotant(grilleDepuis(blinkerVertical), std::make_shared<RegleConway>());
    clignotant.iterer();
    const bool instableOk = !clignotant.estStable();
    std::cout << (stableOk ? "[ OK ]    " : "[ ÉCHEC ] ") << "Bloc détecté comme stable\n";
    std::cout << (instableOk ? "[ OK ]    " : "[ ÉCHEC ] ") << "Clignotant non détecté comme stable\n";
    echecs += (stableOk ? 0 : 1) + (instableOk ? 0 : 1);

    const int total = static_cast<int>(cas.size()) + 2;
    std::cout << '\n' << (total - echecs) << " / " << total << " tests réussis\n";
    return echecs;
}
