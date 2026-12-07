
# Cible par défaut : c'est la première cible du fichier, donc "make" tout
# court revient à "make all", qui construit l'exécutable ./main.
all: main

# Compilateur utilisé (clang++). On peut le changer au lancement : make CXX=g++
CXX = clang++
# -std=c++20 : standard annoncé dans le README. -O2 : optimisé (main-debug repasse en -O0).
# -Wmost -Werror : tout avertissement est une erreur. -pthread : threads du bonus 4.
# -g : ajoute les informations de débogage (noms des variables, numéros de ligne).
# "override" + "+=" : même si on passe CXXFLAGS en ligne de commande, ces
# options sont quand même ajoutées.
override CXXFLAGS += -std=c++20 -O2 -g -Wmost -Werror -pthread
# Les bibliothèques se placent APRÈS les sources : l'éditeur de liens Linux l'exige.
# LDLIBS : bibliothèques SFML à lier (-lsfml-graphics = libsfml-graphics).
LDLIBS = -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-network -lsfml-system

# Sources de l'application : tout sauf le dossier tests/ (qui a son propre main).
# $(shell ...) exécute une commande et récupère sa sortie. Ici, find liste
# tous les .cpp en sautant (-prune) le cache de ccls et le dossier tests ;
# le sed protège les éventuels espaces dans les noms de fichiers.
SRCS = $(shell find . -name '.ccls-cache' -type d -prune -o -path './tests' -prune -o -type f -name '*.cpp' -print | sed -e 's/ /\\ /g')
# Tous les .h : ils sont mis en dépendance pour que la modification d'un
# en-tête provoque bien une recompilation.
HEADERS = $(shell find . -name '.ccls-cache' -type d -prune -o -type f -name '*.h' -print)
# Sources des tests : les fichiers de tests + tout le code de l'application sauf son main.cpp.
# filter-out retire ./main.cpp de la liste : sinon il y aurait deux fonctions main.
TEST_SRCS = $(shell find tests -type f -name '*.cpp') $(filter-out ./main.cpp,$(SRCS))

# Règle "cible: dépendances" puis la commande (indentée par une tabulation).
# La cible est reconstruite dès qu'une dépendance est plus récente qu'elle.
# $@ désigne le nom de la cible (ici "main").
main: $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRCS) $(LDLIBS) -o "$@"

# Version de débogage : -O0 désactive les optimisations (le pas-à-pas dans le
# débogueur suit alors exactement le code). -U_FORTIFY_SOURCE évite un
# avertissement de certaines distributions avec -O0, qui ferait échouer -Werror.
main-debug: $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) -U_FORTIFY_SOURCE -O0 $(SRCS) $(LDLIBS) -o "$@"

# make test : compile puis exécute tous les tests unitaires (à lancer depuis la racine du projet).
# -Isrc -Itests : ajoute ces dossiers aux chemins de recherche des #include,
# pour que les tests puissent écrire #include "Grille.h" sans le chemin complet.
test-runner: $(TEST_SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) -Isrc -Itests $(TEST_SRCS) $(LDLIBS) -o "$@"

test: test-runner
	./test-runner

# Supprime les exécutables générés (rm -f : pas d'erreur s'ils n'existent pas).
clean:
	rm -f main main-debug test-runner

# .PHONY : ces cibles ne correspondent pas à des fichiers. Sans ça, un fichier
# nommé "test" ou "clean" dans le dossier empêcherait la commande de s'exécuter.
.PHONY: all test clean
