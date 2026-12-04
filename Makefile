all: main

CXX = clang++
# -std=c++20 : standard annoncé dans le README. -O2 : optimisé (main-debug repasse en -O0).
# -Wmost -Werror : tout avertissement est une erreur. -pthread : threads du bonus 4.
override CXXFLAGS += -std=c++20 -O2 -g -Wmost -Werror -pthread
# Les bibliothèques se placent APRÈS les sources : l'éditeur de liens Linux l'exige.
LDLIBS = -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-network -lsfml-system

# Sources de l'application : tout sauf le dossier tests/ (qui a son propre main).
SRCS = $(shell find . -name '.ccls-cache' -type d -prune -o -path './tests' -prune -o -type f -name '*.cpp' -print | sed -e 's/ /\\ /g')
HEADERS = $(shell find . -name '.ccls-cache' -type d -prune -o -type f -name '*.h' -print)
# Sources des tests : les fichiers de tests + tout le code de l'application sauf son main.cpp.
TEST_SRCS = $(shell find tests -type f -name '*.cpp') $(filter-out ./main.cpp,$(SRCS))

main: $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRCS) $(LDLIBS) -o "$@"

main-debug: $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) -U_FORTIFY_SOURCE -O0 $(SRCS) $(LDLIBS) -o "$@"

# make test : compile puis exécute tous les tests unitaires (à lancer depuis la racine du projet).
test-runner: $(TEST_SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) -Isrc -Itests $(TEST_SRCS) $(LDLIBS) -o "$@"

test: test-runner
	./test-runner

clean:
	rm -f main main-debug test-runner

.PHONY: all test clean
