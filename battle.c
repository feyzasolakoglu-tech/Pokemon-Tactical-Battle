#include <stdio.h>
#include "battle.h"
#include "board.h"
#include <string.h>

// kullanıcının yanlış yazdığı girdiyi temizlemek ve yeni bir giriş yapabilmesini sağlamak
void clearInputBuffer()
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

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

        if (result == EOF)
        {
            return 0;
        }

        if (result != 1)
        { // girilen degerin sayi olup olmadigini kontrol eder
            printf("Invalid input. Please enter a number.\n");

            clearInputBuffer();
            action = 0;
            continue;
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

        // girisin sona erip ermedigini kontrol eder
        if (result == EOF)
        {
            return 0;
        }

        // girilen degerin sayi olup olmadigini kontrol eder
        if (result != 1)
        {
            printf("Invalid input. Please enter a number.\n");

            clearInputBuffer();
            choice = 0; // secimi gecersiz bir değere ayarlıyoruz cünkü geçerli saldırı seçimlerimiz 1, 2, 3 ve 4
            continue;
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

        if (result == EOF)
        {
            return 0;
        }

        if (result != 1)
        {
            printf("Invalid input. Please enter a number.\n");

            clearInputBuffer();
            choice = 0;
            continue;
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

int selectMovement(const Player *player, const Player *opponent,
                   Position *target)
{

    if (player == NULL || opponent == NULL || target == NULL)
    {
        printf("Error: Invalid pointer.\n");
        return 0;
    }

    int valid; // oyuncunun seçtiği konumun hareket kurallarına uygun olup olmadığını saklayacak

    do
    {
        valid = 1;

        printf("Please enter target x and y: ");

        int result = scanf("%d %d", &target->x, &target->y);

        if (result == EOF)
        {
            return 0;
        }

        if (result != 2)
        {
            printf("Invalid input. Please enter two numbers.\n");

            clearInputBuffer();
            valid = 0;
            continue;
        }

        if (target->x < 0 || target->x >= BOARD_SIZE ||
            target->y < 0 || target->y >= BOARD_SIZE)
        {
            printf("Invalid position. Target is outside the board.\n");
            valid = 0;
        }

        // hedef konumun rakibin konumuyla ayni olup olmadigini kontrol ediyor
        else if (target->x == opponent->position.x &&
                 target->y == opponent->position.y)
        {
            printf("Invalid position. Opponent is in this cell.\n");
            valid = 0;
        }

        else
        {
            // mevcut konum ile hedef konum arasindaki mesafeyi hesaplar
            int distance = calculateDistance(player->position, *target);

            // hareket mesafesinin gecerli olup olmadigini kontrol eder
            if (distance < 1 || distance > 3)
            {
                printf("Invalid distance. You can move between 1 and 3 cells.\n");
                valid = 0;
            }
        }

    } while (valid == 0);

    return 1;
}

// oyuncunun aktif Pokemonunu degistirir
void switchPokemon(Player *player, int choice)
{
    player->currentIndex = choice;

    printf("%s switched to %s.\n", player->name, player->Pokemons[choice - 1].name);
}

// oyuncunun konumunu gunceller
void movePlayer(Player *player, Position target)
{
    player->position = target;
}

// saldırı turunun rakibin turune karsi etki katsayısını bulur
double getTypeEffect(const Type *attackType, const Type *defenseType)
{
    for (int i = 0; i < EFFECT_COUNT; i++)
    {
        // rakibin turunu dizide arar
        if (strcmp(attackType->effects[i].defName, defenseType->name) == 0)
        {
            return attackType->effects[i].multiplier;
        }
    }

    return 1.0;
}

// hayatta olan sıradaki Pokemonu bulur
int findNextPokemon(const Player *player)
{
    // İlk uygun Pokemonu bulmak için önce aktif Pokemon'dan sonrakilere bakıyor
    //  bulamazsa başa dönüp aramaya devam eder. (ikinci for'la)
    for (int i = player->currentIndex; i < 6; i++)
    {
        if (player->Pokemons[i].currentHP > 0)
        {
            return i + 1;
        }
    }

    for (int i = 0; i < player->currentIndex - 1; i++)
    {
        if (player->Pokemons[i].currentHP > 0)
        {
            return i + 1;
        }
    }

    return 0;
}

// saldirinin hasarini hesaplar ve rakibin HP degerini gunceller
void applyDamage(Player *attacker, Player *defender, int attackChoice, char summary[])
{

    // saldiran oyuncunun aktif pokemonuna erisiyor
    const Pokemon *attackingPokemon = &attacker->Pokemons[attacker->currentIndex - 1];

    Pokemon *defendingPokemon = &defender->Pokemons[defender->currentIndex - 1];

    // saldiran pokemonun sectigi saldiriya erisir
    const Move *selectedMove = &attackingPokemon->moves[attackChoice - 1];

    // bayilmis Pokemonlarin savasmasini engeller
    if (attackingPokemon->currentHP <= 0 ||
        defendingPokemon->currentHP <= 0)
    {
        return;
    }

    int distance = calculateDistance(attacker->position, defender->position);

    // rakibin saldiri menzili icinde olup olmadigini kontrol ediyor
    if (distance > selectedMove->range)
    {
        printf("Target is out of range.\n");
        sprintf(summary, "%s: Target out of range", attackingPokemon->name);
        return;
    }

    double attack;
    double defense;

    if (selectedMove->category == PHYSICAL)
    {
        attack = attackingPokemon->attack;
        defense = defendingPokemon->defense;
    }
    else
    {
        attack = attackingPokemon->spAtk;
        defense = defendingPokemon->spDef;
    }
    // rakibin birinci turune karsi etki katsayısını hesaplar
    double typeEffect1 = getTypeEffect(&selectedMove->type,
                                       &defendingPokemon->types[0]);

    // ikinci turune karsi
    double typeEffect2 = getTypeEffect(&selectedMove->type,
                                       &defendingPokemon->types[1]);

    double stab = 1.0;

    //  saldırı turu Pokemonun kendi turuyle eslesirse bonus verir
    if (strcmp(selectedMove->type.name, attackingPokemon->types[0].name) == 0 ||
        strcmp(selectedMove->type.name, attackingPokemon->types[1].name) == 0)
    {
        stab = 1.5;
    }

    if (defense <= 0)
    {
        return;
    }

    double damage = selectedMove->power * (attack / defense) * typeEffect1 * typeEffect2 * stab;

    if (damage > defendingPokemon->currentHP)
    {
        damage = defendingPokemon->currentHP;
    }

    int damageAmount = (int)damage;

    // rakibin HP degerini azaltir
    defendingPokemon->currentHP -= damageAmount;

    sprintf(summary, "%s used %s (%d damage)", attackingPokemon->name, selectedMove->name,
            damageAmount);

    // saldiri sonucunu ekrana yazdirir
    printf("%s used %s and dealt %d damage to %s.\n",
           attackingPokemon->name, selectedMove->name,
           damageAmount, defendingPokemon->name);

    // rakibin kalan HP degerini ekrana yazdirir
    printf("Remaining HP: %d/%d\n",
           defendingPokemon->currentHP, defendingPokemon->maxHP);

    // rakibin Pokemonu bayıldıysa sıradaki uygun Pokemonu bulur
    if (defendingPokemon->currentHP <= 0)
    {
        printf("%s fainted!\n", defendingPokemon->name);
        int nextPokemon = findNextPokemon(defender);

        if (nextPokemon != 0)
        {
            switchPokemon(defender, nextPokemon);
        }
        else
        {
            printf("%s has no available Pokemon left.\n", defender->name);
        }
    }
}

void playRound(Player *p1, Player *p2, RoundLog *log, int number)
{
    int action1;
    int action2;

    int attack1 = 0;
    int attack2 = 0;

    int pokemon1 = 0;
    int pokemon2 = 0;

    // oyuncularin turda yaptiklari islemleri saklar
    char summary1[100] = "";
    char summary2[100] = "";

    // oyuncularin gitmek istedikleri konumlari saklar
    Position target1 = {0};
    Position target2 = {0};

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
    log->summary[0] = '\0';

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
    {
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

    else if (action1 == 3)
    {
        if (selectMovement(p1, p2, &target1) == 0)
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

    else if (action2 == 3)
    {
        if (selectMovement(p2, p1, &target2) == 0)
        {
            return;
        }
    }

    // Pokemon degistirme islemini uygular
    if (action1 == 2)
    {
        switchPokemon(p1, pokemon1);
        sprintf(summary1, "Player 1 switched to %s", p1->Pokemons[p1->currentIndex - 1].name);
    }

    if (action2 == 2)
    {
        switchPokemon(p2, pokemon2);
        sprintf(summary2, "Player 2 switched to %s", p2->Pokemons[p2->currentIndex - 1].name);
    }

    // sadece birinci oyuncunun hareket ettigi durumu kontrol eder
    if (action1 == 3 && action2 != 3)
    {
        movePlayer(p1, target1);
    }

    // sadece ikinci oyuncunun
    else if (action2 == 3 && action1 != 3)
    {
        movePlayer(p2, target2);
    }

    // ikisi de hareket etmek isterse
    else if (action1 == 3 && action2 == 3)
    {
        // oyuncularin aktif Pokemonlarinin hizlarini alir
        int speed1 = p1->Pokemons[p1->currentIndex - 1].speed;
        int speed2 = p2->Pokemons[p2->currentIndex - 1].speed;

        // oyuncularin farkli hucrelere gitmek isteyip istemedigini kontrol eder
        if (target1.x != target2.x || target1.y != target2.y)
        {
            if (speed1 >= speed2)
            {
                movePlayer(p1, target1);
                movePlayer(p2, target2);
            }
            else
            {
                movePlayer(p2, target2);
                movePlayer(p1, target1);
            }
        }
        else
        {
            if (speed1 >= speed2)
            {
                movePlayer(p1, target1);
                printf("%s cannot move. Target cell is occupied.\n", p2->name);
            }
            else
            {
                movePlayer(p2, target2);
                printf("%s cannot move. Target cell is occupied.\n", p1->name);
            }
        }
    }

    // oyuncularin hareket sonrasindaki konumlarini kaydeder
    if (action1 == 3)
    {
        sprintf(summary1, "Player 1 position: (%d,%d)", p1->position.x, p1->position.y);
    }

    if (action2 == 3)
    {
        sprintf(summary2, "Player 2 position: (%d,%d)", p2->position.x, p2->position.y);
    }

    // birinci oyuncunun saldırısinı uygular
    if (action1 == 1 && action2 != 1)
    {
        applyDamage(p1, p2, attack1, summary1);
    }

    else if (action2 == 1 && action1 != 1)
    {
        applyDamage(p2, p1, attack2, summary2);
    }

    else if (action1 == 1 && action2 == 1)
    {
        int speed1 = p1->Pokemons[p1->currentIndex - 1].speed;
        int speed2 = p2->Pokemons[p2->currentIndex - 1].speed;

        // Pokemon bayılınca currentIndex degiecegi icin eski indeksi saklıyorum
        // Boylece yeni gelen Pokemonun ayni turda saldırmasini engelliyorum.
        int oldIndex1 = p1->currentIndex;
        int oldIndex2 = p2->currentIndex;

        if (speed1 >= speed2)
        {
            applyDamage(p1, p2, attack1, summary1);

            // ikinci Pokemon hayattaysa saldirir
            if (p2->Pokemons[oldIndex2 - 1].currentHP > 0)
            {
                applyDamage(p2, p1, attack2, summary2);
            }
            else
            {
                sprintf(summary2, "Player 2 fainted before attacking");
            }
        }
        else
        {
            applyDamage(p2, p1, attack2, summary2);

            if (p1->Pokemons[oldIndex1 - 1].currentHP > 0)
            {
                applyDamage(p1, p2, attack1, summary1);
            }
            else
            {
                sprintf(summary1, "Player 1 fainted before attacking");
            }
        }
    }
        // iki oyuncunun ozetini birlestirir
    sprintf(log->summary, "%.98s - %.98s", summary1, summary2);
}