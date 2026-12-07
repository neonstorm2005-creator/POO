// =============================================================================
// Application.cpp
// Implémentation de la classe Application : validation des arguments, puis
// création des objets du jeu et lancement du mode console ou graphique.
// =============================================================================
#include "Application.h"
#include <filesystem>  // std::filesystem::path, pour extraire le nom du fichier (C++17)
#include <iostream>    // std::cout et std::cerr
#include <memory>      // std::make_shared
#include <stdexcept>   // std::exception (et ses dérivées comme runtime_error)
#include "EcrivainGrille.h"
#include "InterfaceConsole.h"
#include "InterfaceGraphique.h"
#include "LecteurGrille.h"
#include "RegleConway.h"
#include "Simulation.h"

// "Application::" indique qu'on définit ici la méthode executer de la classe
// Application (elle a été seulement déclarée dans le .h).
int Application::executer(const std::vector<std::string>& args) const {
    // On vérifie tout AVANT de faire quoi que ce soit : si les arguments sont
    // faux, on s'arrête tout de suite avec un message clair plutôt que de
    // planter plus loin (robustesse).
    if (!argumentsValides(args)) {
        afficherUsage();
        return 1;
    }
    return lancer(args);
}

bool Application::argumentsValides(const std::vector<std::string>& args) const {
    // args[0] = fichier, args[1] = mode, args[2] = nombre, args[3] = option (facultative)
    // On teste la taille en premier : accéder à args[1] sur un vecteur trop
    // petit serait un comportement indéfini (lecture en dehors du tableau).
    if (args.size() != 3 && args.size() != 4) {
        return false;
    }
    // On range chaque condition dans un booléen bien nommé : la ligne du return
    // se lit alors presque comme une phrase.
    bool modeValide = args[1] == "--console" || args[1] == "--gui";
    // Si on a 3 arguments, il n'y a pas d'option : c'est valide.
    // Sinon, la 4e ne peut être que --torique. Grâce au || (évaluation
    // paresseuse), args[3] n'est lu que si args.size() vaut 4.
    bool optionValide = args.size() == 3 || args[3] == "--torique";
    return modeValide && optionValide && estUnNombrePositif(args[2]);
}

bool Application::estUnNombrePositif(const std::string& texte) const {
    // On limite à 6 chiffres : ça évite que std::stoi lève une exception
    // out_of_range si quelqu'un tape un nombre énorme.
    if (texte.empty() || texte.size() > 6) {
        return false;  // vide, ou trop grand (plus de 999 999)
    }
    // Boucle "for each" (range-based for) : c prend tour à tour chaque caractère.
    for (char c : texte) {
        // Les chiffres '0' à '9' se suivent dans la table ASCII, on peut donc
        // comparer directement les caractères.
        if (c < '0' || c > '9') {
            return false;
        }
    }
    // stoi = "string to int". Ici on est sûr que la chaîne ne contient que des
    // chiffres, donc la conversion ne peut pas échouer. Reste à refuser 0.
    return std::stoi(texte) > 0;
}

void Application::afficherUsage() const {
    // std::cerr = sortie d'erreur : on n'y mélange pas les messages d'erreur
    // avec les résultats normaux (qui vont sur std::cout).
    std::cerr << "Usage : ./main fichier.txt --console N [--torique]\n";
    std::cerr << "        ./main fichier.txt --gui DELAI_MS [--torique]\n";
}

int Application::lancer(const std::vector<std::string>& args) const {
    // Opérateur ternaire : condition ? valeur_si_vrai : valeur_si_faux.
    // Les arguments sont déjà validés, donc s'il y en a 4, le dernier est forcément --torique.
    TypeTopologie type = (args.size() == 4) ? TypeTopologie::Torique : TypeTopologie::Plane;
    // try / catch : toutes les erreurs "prévues" (fichier introuvable, mauvais
    // format...) sont levées sous forme d'exceptions plus bas dans le code.
    // On les attrape toutes ici, à un seul endroit, pour afficher un message propre.
    try {
        if (args[1] == "--console") {
            return lancerConsole(args[0], std::stoi(args[2]), type);
        }
        // Pas besoin de "else" : si on était en mode console, on serait déjà sorti avec le return.
        return lancerGraphique(args[0], std::stoi(args[2]), type);
    } catch (const std::exception& erreur) {  // fichier absent, format incorrect...
        // On attrape par référence constante : pas de copie, et on garde le
        // vrai type de l'exception, donc what() renvoie le bon message (polymorphisme).
        std::cerr << "Erreur : " << erreur.what() << "\n";
        return 1;
    }
}

int Application::lancerConsole(const std::string& fichier, int iterations, TypeTopologie type) const {
    // 1. On lit le fichier : le lecteur construit directement une Grille.
    LecteurGrille lecteur;
    // 2. On crée la simulation avec la règle de Conway.
    //    make_shared crée l'objet RegleConway et le shared_ptr en une seule
    //    étape. La Simulation attend un shared_ptr<RegleDeVie> : on peut lui
    //    donner une RegleConway car c'est une classe fille (polymorphisme).
    Simulation simulation(lecteur.lire(fichier, type), std::make_shared<RegleConway>());
    // 3. On crée l'observateur console, qui écrira chaque génération dans un fichier.
    //    EcrivainGrille() crée un objet temporaire passé directement au constructeur.
    InterfaceConsole console(EcrivainGrille(), dossierSortie(fichier));
    // On passe l'adresse (&) de console : la simulation garde un pointeur vers
    // elle, sans en devenir propriétaire. console reste vivante jusqu'à la fin
    // de cette fonction, donc plus longtemps que les appels à iterer() : pas de risque.
    simulation.ajouterObservateur(&console);
    console.surGeneration(simulation.getGrille(), 0);  // génération 0 = grille de départ
    // On s'arrête au premier des deux cas : nombre d'itérations atteint, ou grille
    // qui n'évolue plus (spécification fonctionnelle n°4 du sujet).
    while (simulation.getGeneration() < iterations && !simulation.estStable()) {
        // À chaque tour, iterer() prévient la console qui écrit le fichier tout
        // seul : Application n'a pas besoin de s'en occuper.
        simulation.iterer();
    }
    std::cout << "Fin a la generation " << simulation.getGeneration() << " : resultats dans " << dossierSortie(fichier) << "/\n";
    return 0;
}

int Application::lancerGraphique(const std::string& fichier, int delaiMs, TypeTopologie type) const {
    // Même construction que pour la console : seule l'interface change.
    // C'est tout l'intérêt du découplage métier / affichage.
    LecteurGrille lecteur;
    Simulation simulation(lecteur.lire(fichier, type), std::make_shared<RegleConway>());
    InterfaceGraphique interface(delaiMs);
    simulation.ajouterObservateur(&interface);
    interface.lancer(simulation);  // à partir d'ici, c'est l'interface qui pilote la boucle
    // On n'arrive ici qu'une fois la fenêtre fermée par l'utilisateur.
    return 0;
}

std::string Application::dossierSortie(const std::string& fichier) const {
    // "examples/glider.txt" -> "glider_out" : stem() donne le nom du fichier sans dossier ni extension.
    // .string() reconvertit le path en std::string pour pouvoir lui coller "_out" avec +.
    return std::filesystem::path(fichier).stem().string() + "_out";
}
