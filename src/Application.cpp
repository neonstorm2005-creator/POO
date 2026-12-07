// Application : vérifie les arguments et lance le bon mode.
#include "Application.h"
#include <filesystem>
#include <iostream>
#include <memory>
#include <stdexcept>
#include "EcrivainGrille.h"
#include "InterfaceConsole.h"
#include "InterfaceGraphique.h"
#include "LecteurGrille.h"
#include "RegleConway.h"
#include "Simulation.h"

int Application::executer(const std::vector<std::string>& args) const {
    if (!argumentsValides(args)) {
        afficherUsage();
        return 1;
    }
    return lancer(args);
}

bool Application::argumentsValides(const std::vector<std::string>& args) const {
    // Ordre : fichier, mode, nombre, option --torique facultative.
    if (args.size() != 3 && args.size() != 4) {
        return false;
    }
    bool modeValide = args[1] == "--console" || args[1] == "--gui";
    bool optionValide = args.size() == 3 || args[3] == "--torique";
    return modeValide && optionValide && estUnNombrePositif(args[2]);
}

bool Application::estUnNombrePositif(const std::string& texte) const {
    if (texte.empty() || texte.size() > 6) {
        return false;  // vide ou trop grand
    }
    for (char c : texte) {
        if (c < '0' || c > '9') {
            return false;
        }
    }
    return std::stoi(texte) > 0;
}

void Application::afficherUsage() const {
    std::cerr << "Usage : ./main fichier.txt --console N [--torique]\n";
    std::cerr << "        ./main fichier.txt --gui DELAI_MS [--torique]\n";
}

int Application::lancer(const std::vector<std::string>& args) const {
    TypeTopologie type = (args.size() == 4) ? TypeTopologie::Torique : TypeTopologie::Plane;
    try {
        if (args[1] == "--console") {
            return lancerConsole(args[0], std::stoi(args[2]), type);
        }
        return lancerGraphique(args[0], std::stoi(args[2]), type);
    } catch (const std::exception& erreur) {  // fichier absent ou mal écrit
        std::cerr << "Erreur : " << erreur.what() << "\n";
        return 1;
    }
}

int Application::lancerConsole(const std::string& fichier, int iterations, TypeTopologie type) const {
    LecteurGrille lecteur;
    Simulation simulation(lecteur.lire(fichier, type), std::make_shared<RegleConway>());
    InterfaceConsole console(EcrivainGrille(), dossierSortie(fichier));
    simulation.ajouterObservateur(&console);
    console.surGeneration(simulation.getGrille(), 0);  // génération 0 : grille de départ
    while (simulation.getGeneration() < iterations && !simulation.estStable()) {
        simulation.iterer();
    }
    std::cout << "Fin a la generation " << simulation.getGeneration() << " : resultats dans " << dossierSortie(fichier) << "/\n";
    return 0;
}

int Application::lancerGraphique(const std::string& fichier, int delaiMs, TypeTopologie type) const {
    LecteurGrille lecteur;
    Simulation simulation(lecteur.lire(fichier, type), std::make_shared<RegleConway>());
    InterfaceGraphique interface(delaiMs);
    simulation.ajouterObservateur(&interface);
    interface.lancer(simulation);  // la fenêtre prend la main
    return 0;
}

std::string Application::dossierSortie(const std::string& fichier) const {
    // "examples/glider.txt" donne "glider_out".
    return std::filesystem::path(fichier).stem().string() + "_out";
}
