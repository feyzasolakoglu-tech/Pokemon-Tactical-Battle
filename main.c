#include <stdio.h>
#include "board.h"
#include <string.h>

/* Temporary test code for the Board System.
Sample data is used because the input files are not yet available.
This test code will be replaced after initialization is implemented. */


int main(void)
{
    Player p1 = {0};
    Player p2 = {0};
    p1.currentIndex = 2;
    p2.currentIndex = 1;
    
    strcpy(p1.Pokemons[0].name, "Pikachu");
    strcpy(p1.Pokemons[1].name, "Bulbasaur");
    strcpy(p2.Pokemons[0].name, "Charmander");
    

    p1.Pokemons[1].maxHP = 90;
    p1.Pokemons[1].currentHP = 45;

    p2.Pokemons[0].maxHP = 80;
    p2.Pokemons[0].currentHP = 60;

    p1.position.x = 3;
    p1.position.y = 2;

    p2.position.x = 7;
    p2.position.y = 6;

    printBoard(&p1, &p2);

    return 0;
}