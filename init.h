#ifndef INIT_H
#define INIT_H

#include "structs.h"

int initializeTypes(Type Types[]);

int initializeMoves(Type Types[], Move **Moves, int *moveCount);

int initializePokemons(Type Types[], Move Moves[], int moveCount,
                       Pokemon **Pokemons, int *pokemonCount);

int initialize(Type Types[], Move **Moves, int *moveCount,
               Pokemon **Pokemons, int *pokemonCount,
               Player *p1, Player *p2);
void freeMemory(Move *Moves, Pokemon *Pokemons);
#endif