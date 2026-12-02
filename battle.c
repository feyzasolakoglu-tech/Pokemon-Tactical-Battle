#include <stdio.h>
#include "battle.h"
#include "board.h"

int selectAction(int playerNumber)
{
    int action;
    int result;

    do
    {
        printf("\nPlayer %d, select an action:\n", playerNumber);
        printf("1 - Attack\n");
        printf("2 - Change Pokemon\n");
        printf("3 - Move\n");
        printf("Your choice: ");

        result = scanf("%d", &action); // result is 1 if scanf reads a number

        if (result != 1)
        { // check if the input is a number
            printf("Invalid input. Please enter a number.\n");
            return 0;
        }

        if (action < 1 || action > 3)
        { // check if the choice is valid
            printf("Invalid choice. Try again.\n");
        }

    } while (action < 1 || action > 3);

    return action;
}

int selectAttack(const Pokemon *pokemon)
{
    int choice;
    int result;

    if (pokemon == NULL)
    {
        printf("Error: Invalid Pokemon pointer.\n");
        return 0;
    }

    do
    {
        printf("\nSelect an attack:\n");

        for (int i = 0; i < 4; i++)
        {
            printf("%d - %s (range %d)\n", i + 1, pokemon->moves[i].name, pokemon->moves[i].range);
        }

        printf("Your choice: ");
        result = scanf("%d", &choice);

        // check if the input is a number
        if (result != 1)
        {
            printf("Invalid input. Please enter a number.\n");
            return 0;
        }

        // check if the choice is valid
        if (choice < 1 || choice > 4)
        {
            printf("Invalid choice. Try again.\n");
        }

    } while (choice < 1 || choice > 4);

    return choice;
}

int selectPokemon(const Player *player)
{
    int choice;
    int result;

    // check if the player pointer is valid
    if (player == NULL)
    {
        printf("Error: Invalid player pointer.\n");
        return 0;
    }
    do
    {
        printf("\nSelect a Pokemon:\n");

        for (int i = 0; i < 6; i++)
        {

            // Show only Pokemon that are still alive
            if (player->Pokemons[i].currentHP > 0)
            {
                printf("%d - %s\n", i + 1, player->Pokemons[i].name);
            }
        }

        printf("Your choice: ");
        result = scanf("%d", &choice);

        // Check if the input is a number
        if (result != 1)
        {
            printf("Invalid input. Please enter a number.\n");
            return 0;
        }

        // Check if the choice is between 1 and 6
        if (choice < 1 || choice > 6)
        {
            printf("Invalid choice. Try again.\n");
        }

        // Check if the chosen Pokemon is alive
        else if (player->Pokemons[choice - 1].currentHP <= 0)
        {
            printf("This Pokemon is not available.\n");
        }

    } while (choice < 1 || choice > 6 ||
             player->Pokemons[choice - 1].currentHP <= 0);

    return choice;
}

void playRound(Player *p1, Player *p2, RoundLog *log, int number)
{
    int action1; // what does player1 want to do?
    int action2;

    int attack1 = 0; // which attack did player1 chooe?a
    int attack2 = 0;

    int pokemon1 = 0; // Which Pokemon did player 1 choose?
    int pokemon2 = 0;

    if (p1 == NULL || p2 == NULL || log == NULL)
    {
        printf("Error: Invalid pointer.\n");
        return;
    }

    // Check if Pokemon indices are valid
    if (p1->currentIndex < 1 || p1->currentIndex > 6 ||
        p2->currentIndex < 1 || p2->currentIndex > 6)
    {
        printf("Error: Invalid Pokemon index.\n");
        return;
    }

    log->roundNumber = number;

    printf("\n--- Round %d ---\n", number);

    printBoard(p1, p2);

    action1 = selectAction(1);

    // stop the round if the input is invalid
    if (action1 == 0)
    {
        return;
    }

    action2 = selectAction(2);

    if (action2 == 0)
    {
        return;
    }

    if (action1 == 1)
    { // Player 1 attack selection

        // Address of the Pokemon fighting now
        const Pokemon *active1 = &p1->Pokemons[p1->currentIndex - 1];

        /*  active1: Pokemon fighting now
            selectAttack: shows 4 attacks and asks the player to choose
            attack1: saves the player's choice  */

        attack1 = selectAttack(active1);

        // stop the round if the input is invalid
        if (attack1 == 0)
        {
            return;
        }
    }

    else if (action1 == 2)
    {
        pokemon1 = selectPokemon(p1);

        if (pokemon1 == 0)
        {
            return;
        }
    }

    if (action2 == 1)
    {
        const Pokemon *active2 = &p2->Pokemons[p2->currentIndex - 1];

        attack2 = selectAttack(active2);

        if (attack2 == 0)
        {
            return;
        }
    }

    else if (action2 == 2)
    {
        pokemon2 = selectPokemon(p2);

        if (pokemon2 == 0)
        {
            return;
        }
    }
}