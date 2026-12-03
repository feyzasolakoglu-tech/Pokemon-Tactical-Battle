#include <stdio.h>
#include "board.h"
#include "battle.h"
#include "init.h"
#include <string.h>

/* Temporary test code for the Board System.
Sample data is used because the input files are not yet available.
This test code will be replaced after initialization is implemented. */


int main()
{
    // Türleri okumak için test dizisi oluşturur
    Type Types[TYPE_COUNT] = {0};

    // Tür bilgilerini dosyadan okur
    if (initializeTypes(Types) == 0) {
    return 1;
}

    // Okunan bütün Pokemon türlerini ekrana yazdırır
    for (int i = 0; i < TYPE_COUNT; i++) {
        printf("%d - %s\n", i + 1, Types[i].name);
    }

    printf("\n%s -> %s: %.1f\n",
           Types[1].effects[3].atkName,
           Types[1].effects[3].defName,
           Types[1].effects[3].multiplier);

    printf("%s -> %s: %.1f\n",
           Types[1].effects[2].atkName,
           Types[1].effects[2].defName,
           Types[1].effects[2].multiplier);

    printf("%s -> %s: %.1f\n",
           Types[4].effects[8].atkName,
           Types[4].effects[8].defName,
           Types[4].effects[8].multiplier);


    // Her türün None etkileşimini ekrana yazdırır
    printf("\nNone Effect Test:\n");

    for (int i = 0; i < TYPE_COUNT; i++) {
        printf("%s -> %s: %.1f\n",
               Types[i].effects[TYPE_COUNT].atkName,
               Types[i].effects[TYPE_COUNT].defName,
               Types[i].effects[TYPE_COUNT].multiplier);
    }


    // Bütün türlerin etkileşimlerini ekrana yazdırır
    printf("\nAll Type Effects:\n");

    for (int i = 0; i < TYPE_COUNT; i++) {

        printf("\nType: %s\n", Types[i].name);

        for (int j = 0; j < EFFECT_COUNT; j++) {
            printf("%s -> %s: %.1f\n",
                   Types[i].effects[j].atkName,
                   Types[i].effects[j].defName,
                   Types[i].effects[j].multiplier);
        }
    }


    Player p1 = {0}; //Sample player data
    Player p2 = {0};

    p1.currentIndex = 2;
    p2.currentIndex = 1;

    strcpy(p1.Pokemons[0].name, "Pikachu");
    strcpy(p1.Pokemons[1].name, "Bulbasaur");
    strcpy(p2.Pokemons[0].name, "Charmander");
    strcpy(p1.Pokemons[2].name, "Squirtle");
    strcpy(p2.Pokemons[1].name, "Eevee");
    strcpy(p2.Pokemons[2].name, "Snorlax");


    // HP values for Player 1
    p1.Pokemons[0].maxHP = 75;
    p1.Pokemons[0].currentHP = 50;

    p1.Pokemons[1].maxHP = 90;
    p1.Pokemons[1].currentHP = 45;

    p1.Pokemons[2].maxHP = 80;
    p1.Pokemons[2].currentHP = 0;


    // HP values for Player 2
    p2.Pokemons[0].maxHP = 80;
    p2.Pokemons[0].currentHP = 60;

    p2.Pokemons[1].maxHP = 55;
    p2.Pokemons[1].currentHP = 40;

    p2.Pokemons[2].maxHP = 160;
    p2.Pokemons[2].currentHP = 0;


    // Sample attacks for Bulbasaur
    strcpy(p1.Pokemons[1].moves[0].name, "VineWhip");
    p1.Pokemons[1].moves[0].range = 2;

    strcpy(p1.Pokemons[1].moves[1].name, "SolarBeam");
    p1.Pokemons[1].moves[1].range = 4;

    strcpy(p1.Pokemons[1].moves[2].name, "Tackle");
    p1.Pokemons[1].moves[2].range = 2;

    strcpy(p1.Pokemons[1].moves[3].name, "EnergyBall");
    p1.Pokemons[1].moves[3].range = 4;


    // Sample attacks for Charmander
    strcpy(p2.Pokemons[0].moves[0].name, "Scratch");
    p2.Pokemons[0].moves[0].range = 2;

    strcpy(p2.Pokemons[0].moves[1].name, "Ember");
    p2.Pokemons[0].moves[1].range = 4;

    strcpy(p2.Pokemons[0].moves[2].name, "FireFang");
    p2.Pokemons[0].moves[2].range = 2;

    strcpy(p2.Pokemons[0].moves[3].name, "Flamethrower");
    p2.Pokemons[0].moves[3].range = 4;


    p1.position.x = 3;
    p1.position.y = 2;

    p2.position.x = 7;
    p2.position.y = 6;

    printBoard(&p1, &p2);

    Position a = {0, 0}; //Test minimum and maximum distances
    Position b = {1, 0};
    Position c = {9, 9};

    printf("\nMinimum distance test: %d\n",
           calculateDistance(a, b));

    printf("Maximum distance test: %d\n",
           calculateDistance(a, c));


    printf("\nNULL pointer test:\n");
    printBoard(NULL, &p2);
    printBoard(&p1, NULL);


    printf("\nInvalid index test:\n");

    p1.currentIndex = 0;
    printBoard(&p1, &p2);

    p1.currentIndex = 2; // Restore original index

    p2.currentIndex = 7;
    printBoard(&p1, &p2);

    p2.currentIndex = 1; // Restore original index


    // Test round and action selection
    RoundLog log = {0};
    playRound(&p1, &p2, &log, 1);

    return 0;
}