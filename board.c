#include <stdio.h>
#include "board.h"
#include <stdlib.h>

int calculateDistance(Position a, Position b)
{
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void printBoard(Player *p1, Player *p2)
{
      printf("  ");

    for (int x = 0; x < 10; x++)
    {
        printf("%d ", x);
    }

    printf("\n");

    for (int y = 0; y < 10; y++)
    {
        printf("%d ", y);
        for (int x = 0; x < 10; x++)
        {
            if (x == p1->position.x && y == p1->position.y)
            {
                printf("1 ");
            }
            else if (x == p2->position.x && y == p2->position.y)
            {
                printf("2 ");
            }
            else
            {
                printf(". ");
            }
        }
        printf("\n");
    }

   printf("\nPlayer 1: %s\n",
           p1->Pokemons[p1->currentIndex - 1].name);

    printf("HP: %d/%d\n",
           p1->Pokemons[p1->currentIndex - 1].currentHP,
           p1->Pokemons[p1->currentIndex - 1].maxHP);

    printf("Position: (%d,%d)\n",p1->position.x,p1->position.y);

    printf("\nPlayer 2: %s\n",
           p2->Pokemons[p2->currentIndex - 1].name);

    printf("HP: %d/%d\n",
           p2->Pokemons[p2->currentIndex - 1].currentHP,
           p2->Pokemons[p2->currentIndex - 1].maxHP);

    printf("Position: (%d,%d)\n",p2->position.x,p2->position.y);

    printf("\nDistance: %d\n",
    calculateDistance(p1->position, p2->position));
}