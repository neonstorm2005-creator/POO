#include "Application.h"
#include <exception>
#include <filesystem>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include "EcrivainGrille.h"
#include "InterfaceConsole.h"
#include "InterfaceGraphique.h"
#include "LecteurGrille.h"
#include "RegleConway.h"
#include "Simulation.h"

bool Application::lireParametres(int argc, char* argv[], Parametres& parametres) {
    if (argc != 4 && argc != 5) {
        return false;
    }
    parametres.fichier = argv[1];

    const std::string mode = argv[2];
    if (mode == "--console") {
        parametres.modeConsole = true;
    } else if (mode == "--gui") {
        parametres.modeConsole = false;
    } else {
        return false;
    }

    try {
        std::size_t lus = 0;
        parametres.valeur = std::stoi(argv[3], &lus);
        if (lus != std::string(argv[3]).size()) {
            return false;
        }
    } catch (const std::exception&) {
        return false;
    }

    if (argc == 5) {
        if (std::string(argv[4]) != "--torique") {
            return false;
        }
        parametres.topologie = TypeTopologie::Torique;
    }
    return parametres.valeur > 0;
}

void Application::afficherUsage() {
    std::cerr << "Usage : main fichier.txt --console N [--torique]\n"
                 "        main fichier.txt --gui delai_ms [--torique]\n";
}

// "exemples/glider.txt" -> "glider_out"
std::string Application::dossierSortie(const std::string& fichier) {
    return std::filesystem::path(fichier).stem().string() + "_out";
}

int Application::lancerConsole(const Parametres& parametres) {
    const LecteurGrille lecteur;
    Grille grille = lecteur.lire(parametres.fichier, parametres.topologie);

    Simulation simulation(std::move(grille), std::make_shared<RegleConway>());
    InterfaceConsole console(EcrivainGrille(), dossierSortie(parametres.fichier));
    simulation.ajouterObservateur(&console);

    console.surGeneration(simulation.getGrille(), 0);  // génération 0
    while (simulation.getGeneration() < parametres.valeur) {
        simulation.iterer();
        if (simulation.estStable()) {
            std::cout << "Simulation stable à la génération " << simulation.getGeneration() << ".\n";
            break;
        }
    }
    std::cout << "Résultats dans " << dossierSortie(parametres.fichier) << "/\n";
    return 0;
}

int Application::lancerGraphique(const Parametres& parametres) {
    const LecteurGrille lecteur;
    Grille grille = lecteur.lire(parametres.fichier, parametres.topologie);

    Simulation simulation(std::move(grille), std::make_shared<RegleConway>());
    InterfaceGraphique interface(parametres.valeur);
    simulation.ajouterObservateur(&interface);
    interface.lancer(simulation);
    return 0;
}

int Application::executer(int argc, char* argv[]) const {
    Parametres parametres;
    if (!lireParametres(argc, argv, parametres)) {
        afficherUsage();
        return 1;
    }
    try {
        return parametres.modeConsole ? lancerConsole(parametres) : lancerGraphique(parametres);
    } catch (const std::exception& erreur) {
        std::cerr << "Erreur : " << erreur.what() << '\n';
        return 1;
    }
}
