all: main

CXX = clang++
override CXXFLAGS += -std=c++17 -g -Wmost -Werror
LDLIBS = -lsfml-graphics -lsfml-window -lsfml-system

SRCS = main.cpp $(wildcard src/*.cpp)
HEADERS = $(wildcard src/*.h)

# Les tests n'utilisent ni SFML ni la ligne de commande : on retire l'interface graphique et Application.
TEST_SRCS = $(wildcard tests/*.cpp) $(filter-out src/InterfaceGraphique.cpp src/Application.cpp, $(wildcard src/*.cpp))
TEST_HEADERS = $(wildcard tests/*.h) $(HEADERS)

main: $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o "$@" $(LDLIBS)

main-debug: $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) -U_FORTIFY_SOURCE -O0 $(SRCS) -o "$@" $(LDLIBS)

tests_unitaires: $(TEST_SRCS) $(TEST_HEADERS)
	$(CXX) $(CXXFLAGS) $(TEST_SRCS) -o "$@"

test: tests_unitaires
	./tests_unitaires

clean:
	rm -f main main-debug tests_unitaires

.PHONY: all test clean
