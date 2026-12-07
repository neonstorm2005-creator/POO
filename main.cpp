// =============================================================================
// main.cpp
// Point d'entrée : on range les arguments de la ligne de commande dans un
// vector<string> (sans le nom du programme) et on les donne à Application.
// Exemple : ./main examples/glider.txt --console 10
//
// Le main est volontairement minuscule : il ne contient aucune logique du jeu.
// Tout le travail (vérifier les arguments, lire le fichier, choisir le mode...)
// est confié à la classe Application. Comme ça, main() n'a qu'une seule
// responsabilité : faire le lien entre le système d'exploitation et notre code.
// =============================================================================
#include <string>
#include <vector>
// Guillemets "" et pas chevrons <> : c'est un fichier à nous, le compilateur
// le cherche d'abord à partir du dossier courant.
#include "src/Application.h"

// argc = nombre d'arguments, argv = tableau de chaînes "à la C" (char*).
// argv[0] est toujours le nom du programme lui-même (./main), d'où le i = 1.
int main(int argc, char* argv[]) {
    // On convertit les char* en std::string : c'est plus sûr et plus pratique
    // à manipuler ensuite (comparaison avec ==, size(), etc.).
    std::vector<std::string> args;
    for (int i = 1; i < argc; i++) {
        args.push_back(argv[i]);
    }
    // Objet créé sur la pile : pas de new, il est détruit tout seul à la fin du main.
    Application application;
    // La valeur renvoyée par main() est le code de retour du programme :
    // 0 = tout va bien, autre chose = erreur (utile dans un script ou un terminal).
    return application.executer(args);
}
