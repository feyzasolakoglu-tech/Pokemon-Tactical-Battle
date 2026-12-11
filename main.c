#include <stdio.h>
#include "board.h"
#include "battle.h"
#include "init.h"
#include <stdlib.h>
#include "game.h"

int main()
{
    // Türleri okumak için test dizisi oluşturur
    Type Types[TYPE_COUNT] = {0};

    // saldırı dizisi için pointer oluşturur
    Move *Moves = NULL;

    Pokemon *Pokemons = NULL;

    // Pokemon sayısını saklar
    int pokemonCount = 0;

    // saldırı sayısını saklar
    int moveCount = 0;

    Player p1 = {0};
    Player p2 = {0};

    // butun oyun verilerini ve oyunculari baslatir
    if (initialize(Types, &Moves, &moveCount, &Pokemons, &pokemonCount,
                   &p1, &p2) == 0) {
        return 1;
    }

    
    printf("\nPokemon count: %d\n", pokemonCount);

    
    printf("Move count: %d\n", moveCount);

   
    printf("\n%s Pokemon Team:\n", p1.name);

    for (int i = 0; i < 6; i++) {
        printf("%d - %s | HP: %d/%d\n",
               i + 1, p1.Pokemons[i].name, p1.Pokemons[i].currentHP,
               p1.Pokemons[i].maxHP);
    }

    
    printf("\n%s Pokemon Team:\n", p2.name);

    for (int i = 0; i < 6; i++) {
        printf("%d - %s | HP: %d/%d\n",
               i + 1,
               p2.Pokemons[i].name,
               p2.Pokemons[i].currentHP,
               p2.Pokemons[i].maxHP);
    }

    
    game(&p1, &p2);
    
    free(Pokemons);
    Pokemons = NULL;

    
    free(Moves);
    Moves = NULL;

    return 0;
}