all: main

CXX = clang++
# C++20, code optimisé, tout avertissement bloque la compilation, threads activés.
override CXXFLAGS += -std=c++20 -O2 -g -Wmost -Werror -pthread
# Bibliothèques SFML, placées après les sources.
LDLIBS = -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-network -lsfml-system

# Sources du programme, sans le dossier tests.
SRCS = $(shell find . -name '.ccls-cache' -type d -prune -o -path './tests' -prune -o -type f -name '*.cpp' -print | sed -e 's/ /\\ /g')
HEADERS = $(shell find . -name '.ccls-cache' -type d -prune -o -type f -name '*.h' -print)
# Sources des tests : les tests et le programme sans son main.
TEST_SRCS = $(shell find tests -type f -name '*.cpp') $(filter-out ./main.cpp,$(SRCS))

main: $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRCS) $(LDLIBS) -o "$@"

main-debug: $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) -U_FORTIFY_SOURCE -O0 $(SRCS) $(LDLIBS) -o "$@"

# make test : compile et lance les tests.
test-runner: $(TEST_SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) -Isrc -Itests $(TEST_SRCS) $(LDLIBS) -o "$@"

test: test-runner
	./test-runner

clean:
	rm -f main main-debug test-runner

.PHONY: all test clean
