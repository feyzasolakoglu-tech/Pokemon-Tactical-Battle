#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "battle.h"

// oyuncunun hayatta olan Pokemonu olup olmadigini kontrol eder
int hasAlivePokemon(const Player *player)
{
    for (int i = 0; i < 6; i++)
    {
        if (player->Pokemons[i].currentHP > 0)
        {
            return 1;
        }
    }
    return 0;
}

// oyun dongusunu yonetir
void game(Player *p1, Player *p2)
{
    int roundNumber = 1;
    RoundLog *history = NULL;

    while (hasAlivePokemon(p1) == 1 && hasAlivePokemon(p2) == 1)
    {
        RoundLog *temp = realloc(history, roundNumber * sizeof(RoundLog));

        if (temp == NULL)
        {
            printf("Memory allocation failed.\n");
            free(history);
            return;
        }

        history = temp;

        history[roundNumber - 1].summary[0] = '\0';

        playRound(p1, p2, &history[roundNumber - 1], roundNumber);

        if (history[roundNumber - 1].summary[0] == '\0')
        {
            break;
        }

        roundNumber++;
    }

    // kazanan oyuncuyu belirler
    if (hasAlivePokemon(p1) == 0)
    {
        printf("\n%s wins!\n", p2->name);
    }
    else if (hasAlivePokemon(p2) == 0)
    {
        printf("\n%s wins!\n", p1->name);
    }
    else
    {
        printf("\nGame ended without a winner.\n");
    }

    // savas gecmişini yazdırıyor
    printf("\n--- Battle History ---\n");

    for (int i = 0; i < roundNumber - 1; i++)
    {
        printf("Round %d: %s\n", history[i].roundNumber, history[i].summary);
    }

    free(history);
}