#include <stdio.h>
#include "board.h"
#include "battle.h"
#include "init.h"
#include <string.h>
#include <stdlib.h>

/* Temporary test code for the Board System.
Sample data is used because the input files are not yet available.
This test code will be replaced after initialization is implemented. */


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

    // Tür bilgilerini dosyadan okur
    if (initializeTypes(Types) == 0) {
    return 1;
}
// saldırı bilgilerini başlatır
if (initializeMoves(Types, &Moves, &moveCount) == 0) {
    return 1;
}
// Pokemon bilgilerini başlatır
if (initializePokemons(Types, Moves, moveCount,
                       &Pokemons, &pokemonCount) == 0) {
    free(Moves);
    Moves = NULL;
    return 1;
}
// hesaplanan Pokemon sayısını ekrana yazdırır
printf("\nPokemon count: %d\n", pokemonCount);

 
if (Pokemons != NULL) {
    printf("Pokemon memory allocation successful.\n");
}


printf("\nFirst 5 Pokemons:\n");

for (int i = 0; i < 5 && i < pokemonCount; i++) {

    printf("\nPokemon: %s\n", Pokemons[i].name);
    printf("Type 1: %s\n", Pokemons[i].types[0].name);
    printf("Type 2: %s\n", Pokemons[i].types[1].name);
    printf("Max HP: %d\n", Pokemons[i].maxHP);
    printf("Attack: %d\n", Pokemons[i].attack);
    printf("Defense: %d\n", Pokemons[i].defense);
    printf("Special Attack: %d\n", Pokemons[i].spAtk);
    printf("Special Defense: %d\n", Pokemons[i].spDef);
    printf("Speed: %d\n", Pokemons[i].speed);
}

// pkmonların baslangic canlarini kontrol ediyor
int invalidHPCount = 0;

for (int i = 0; i < pokemonCount; i++) {

    if (Pokemons[i].currentHP != Pokemons[i].maxHP) {
        invalidHPCount++;
    }
}

printf("\nCurrent HP Test:\n");
printf("Invalid HP count: %d\n", invalidHPCount);




// Pokemonlar için ayrılan belleği serbest bırakır
free(Pokemons);
Pokemons = NULL;



// hesaplanan saldırı sayısını ekrana yazdırır
printf("\nMove count: %d\n", moveCount);

if (Moves != NULL) {
    printf("Memory allocation successful.\n");
}

// ayrılan toplam bellek miktarını gösterir
printf("Allocated memory: %zu bytes\n", moveCount * sizeof(Move));

// ilk beş saldırının bilgilerini ekrana yazdırır
printf("\nFirst 5 Moves:\n");

for (int i = 0; i < 5 && i < moveCount; i++) {
    printf("%d - %s | %s | Power: %d | Range: %d\n",
           i + 1,
           Moves[i].name,
           Moves[i].type.name,
           Moves[i].power,
           Moves[i].range);
}

// FirePunch saldırısının tür etkileşimlerini kontrol eder
printf("\nType Matching Test:\n");
printf("Move: %s\n", Moves[6].name);
printf("Type: %s\n", Moves[6].type.name);

for (int j = 0; j < EFFECT_COUNT; j++) {
    printf("%s -> %s: %.1f\n",
           Moves[6].type.effects[j].atkName,
           Moves[6].type.effects[j].defName,
           Moves[6].type.effects[j].multiplier);
}

// saldırı kategorilerini ve menzillerini kontrol eder
int physicalCount = 0;
int specialCount = 0;
int invalidRangeCount = 0;

for (int i = 0; i < moveCount; i++) {

    if (Moves[i].category == PHYSICAL && Moves[i].range == 2) {
        physicalCount++;
    }
    else if (Moves[i].category == SPECIAL && Moves[i].range == 4) {
        specialCount++;
    }
    else {
        invalidRangeCount++;
    }
}

printf("\nCategory and Range Test:\n");
printf("Physical moves: %d\n", physicalCount);
printf("Special moves: %d\n", specialCount);
printf("Invalid moves: %d\n", invalidRangeCount);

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

    // saldırılar için ayrılan belleği serbest bırakır
       free(Moves);
       Moves = NULL;
    return 0;
}