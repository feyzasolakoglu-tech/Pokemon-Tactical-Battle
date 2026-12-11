#include <stdlib.h>
#include "init.h"
#include "game.h"

int main()
{
    // Türleri okumak için test dizisi oluşturur
    Type Types[TYPE_COUNT] = {0};

  
    Move *Moves = NULL;

    Pokemon *Pokemons = NULL;

    // Pokemon sayısını saklar
    int pokemonCount = 0;

    // saldırı sayısını saklar
    int moveCount = 0;

    Player p1 = {0};
    Player p2 = {0};

   
    if (initialize(Types, &Moves, &moveCount, &Pokemons, &pokemonCount,&p1, &p2) == 0) {
        return 1;
    }

    game(&p1, &p2);

    freeMemory(Moves, Pokemons);

    return 0;
}