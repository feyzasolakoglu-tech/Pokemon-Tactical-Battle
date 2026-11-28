#include <stdio.h>
#include "board.h"
#include <stdlib.h>

int calculateDistance(Position a, Position b) // Calculate Manhattan distance
{
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void printBoard(const Player *p1, const Player *p2)
{
    if (p1 == NULL || p2 == NULL)  //Check player pointers
{
    printf("Error: Invalid player pointer.\n");
    return;
}
    // Check Pokemon indices
    if (p1->currentIndex < 1 || p1->currentIndex > 6 || p2->currentIndex < 1 || p2->currentIndex > 6)
{
    printf("Error: Invalid Pokemon index.\n");
    return;
}

    const Pokemon *active1 = &p1->Pokemons[p1->currentIndex - 1];
    const Pokemon *active2 = &p2->Pokemons[p2->currentIndex - 1];
    
      printf("  ");

    for (int x = 0; x < BOARD_SIZE; x++)
    {
        printf("%d ", x);
    }

    printf("\n");

    for (int y = 0; y < BOARD_SIZE; y++)  //Draw the board and place players
    {
        printf("%d ", y);
        for (int x = 0; x < BOARD_SIZE; x++)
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

    printf("\nPlayer 1: %s\n", active1->name);

    printf("HP: %d/%d\n",active1->currentHP, active1->maxHP);

    printf("Position: (%d,%d)\n", p1->position.x, p1->position.y);

    printf("\nPlayer 2: %s\n", active2->name);

    printf("HP: %d/%d\n", active2->currentHP, active2->maxHP);

    printf("Position: (%d,%d)\n", p2->position.x, p2->position.y);

    printf("\nDistance: %d\n", calculateDistance(p1->position, p2->position));
}