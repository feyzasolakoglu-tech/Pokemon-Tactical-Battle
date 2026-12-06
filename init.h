#ifndef INIT_H
#define INIT_H

#include "structs.h"

int initializeTypes(Type Types[]);

int initializeMoves(Type Types[], Move **Moves, int *moveCount);

int initializePokemons(Type Types[], Move Moves[], int moveCount, Pokemon **Pokemons, int *pokemonCount);

#endif