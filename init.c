#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "init.h"
#include <limits.h>
#include <time.h>

int initializeTypes(Type Types[])
{
    if (Types == NULL) {
    printf("Error: Invalid Types pointer.\n");
    return 0;
}
    // dosyayı okuma modunda açıyor
    FILE *file = fopen("types.txt", "r");

    // dosyanın açılıp açılmadığını kontrol ediyor
    if (file == NULL) {
        printf("Error: Could not open types.txt.\n");
        return 0;
    }

    // 18 Pokemon türünü okur
    for (int i = 0; i < TYPE_COUNT; i++) {

        // tür adının doğru okunup okunmadığını kontrol ediyor
        if (fscanf(file, "%31s", Types[i].name) != 1) {
            printf("Error: Could not read type name.\n");
            fclose(file);
            return 0;
        }

        // her türün 18 etkileşimini okur
        for (int j = 0; j < TYPE_COUNT; j++) {

            // savunan türün adını ve hasar çarpanını okur
            if (fscanf(file, "%31s %lf",Types[i].effects[j].defName,
                &Types[i].effects[j].multiplier) != 2) {

                printf("Error: Could not read type effect.\n");
                fclose(file);
                return 0;
            }

            //dış döngüde okuduğumuz saldıran türün adını da kopyalıyoruz
            strcpy(Types[i].effects[j].atkName, Types[i].name);
        }
    
    //kalan son elemana kendimiz veri ekliyoruz
    strcpy(Types[i].effects[TYPE_COUNT].atkName, Types[i].name);
    strcpy(Types[i].effects[TYPE_COUNT].defName, "None");
    Types[i].effects[TYPE_COUNT].multiplier = 1.0;
    }
    
    fclose(file);
    return 1;
}


int countLines(FILE *file)
{
    if (file == NULL) {
        return -1;
    }

    // satır sayısını hesaplar
    int count = 0;
    int ch;
    int hasContent = 0;

    // boş satırları saymadan sadece veri içeren satırların sayısını hesaplar
    while ((ch = fgetc(file)) != EOF) {

        if (ch == '\n') {

            // sadece dolu satırları sayar
            if (hasContent == 1) {
                count++;
            }

            // yeni satıra geçildiğinde içerik bilgisini sıfırlar
            hasContent = 0;
        }
        else if (ch != ' ' && ch != '\t' && ch != '\r') {
            hasContent = 1;
        }
    }

    if (ferror(file)) {
        return -1;
    }

    // son satır yeni satır karakteriyle bitmiyorsa onu da sayar
    if (hasContent == 1) {
        count++;
    }

    return count;
}

int findTypeIndex(Type Types[], const char *typeName)
{
    if (Types == NULL || typeName == NULL) {
        return -1;
    }

    // saldırının türünü Types dizisinde arar

    //bütün türleri dolaşıp doğru türü buluyoruz
    for (int j = 0; j < TYPE_COUNT; j++) {

        // okunan tür adı ile dizideki tür adını karşılaştırır
        if (strcmp(typeName, Types[j].name) == 0) {
            return j;
        }
    }

    return -1;
}


int initializeMoves(Type Types[], Move **Moves, int *moveCount)
{
    if (Types == NULL || Moves == NULL || moveCount == NULL) {
        printf("Error: Invalid pointer.\n");
        return 0;
    }

    // daha önce saldırılar için bellek ayrılıp ayrılmadığını kontrol eder
    if (*Moves != NULL) {
        printf("Error: Moves memory is already allocated.\n");
        return 0;
    }

    FILE *file = fopen("moves.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open moves.txt.\n");
        return 0;
    }

//saldırı sayısını hesaplar ve gerekli dinamik belleği ayırır
    int count = countLines(file);

    if (count == -1) {
        printf("Error: Could not read moves.txt.\n");
        fclose(file);
        return 0;
    }

    // dosyanın boş olup olmadığını kontrol ediyor
    if (count == 0) {
        printf("Error: moves.txt is empty.\n");
        fclose(file);
        return 0;
    }

    // saldırılar için dinamik bellek ayırır
    *Moves = malloc(count * sizeof(Move));

    if (*Moves == NULL) {
        printf("Error: Memory allocation failed.\n");
        fclose(file);
        return 0;
    }

    fclose(file);

    // dosyayı baştan okumak için tekrar açar
    file = fopen("moves.txt", "r");

    if (file == NULL) {
        printf("Error: Could not reopen moves.txt.\n");
        free(*Moves);
        *Moves = NULL;
        *moveCount = 0;
        return 0;
    }

    for (int i = 0; i < count; i++) { //saldırı bilgilerini okuyoruz

        //burda geçici değişken oluşturuyoruz sebebi dosyadaki verilerin türüyle structtaki değişkenlerin türünün aynı olmaması.
        char typeName[32];
        char categoryName[32];
        double power;

        // saldırı bilgilerini dosyadan okur
        if (fscanf(file, "%31s %31s %31s %lf",
                   (*Moves)[i].name, typeName,
                   categoryName, &power) != 4) {

            printf("Error: Could not read move data at record %d.\n", i + 1);
            fclose(file);
            free(*Moves); //bellegi serbest bırakır
            *Moves = NULL; //pointerı sıfırlar
            *moveCount = 0;
            return 0;
        }

        // saldırı gücünün geçerli olup olmadığını kontrol eder
        if (!(power >= 0 && power <= INT_MAX) || power != (int)power) {
            printf("Error: Invalid power %.1f for move '%s'.\n",power, (*Moves)[i].name);
            fclose(file);
            free(*Moves);
            *Moves = NULL;
            *moveCount = 0;
            return 0;
        }

        (*Moves)[i].power = (int)power;

        // saldırının türünü Types dizisinde arar
        int typeIndex = findTypeIndex(Types, typeName);

        // saldırının türü bulunamadığında hata verir
        if (typeIndex == -1) {
           printf("Error: Unknown type '%s' for move '%s'.\n", typeName, (*Moves)[i].name);
            fclose(file);
            free(*Moves);
            *Moves = NULL;
            *moveCount = 0;
            return 0;
        }

        // eşleşen türü tüm hasar etkileşimleriyle birlikte saldırıya kopyalar
        (*Moves)[i].type = Types[typeIndex];

        if (strcmp(categoryName, "Physical") == 0) {
            (*Moves)[i].category = PHYSICAL;
            (*Moves)[i].range = 2;
        }
        else if (strcmp(categoryName, "Special") == 0) {
            (*Moves)[i].category = SPECIAL;
            (*Moves)[i].range = 4;
        }
        else {
            printf("Error: Unknown category '%s' for move '%s'.\n",categoryName, (*Moves)[i].name);
            fclose(file);
            free(*Moves);
            *Moves = NULL;
            *moveCount = 0;
            return 0;
        }
    }

    fclose(file);

    // hesaplanan saldırı sayısını moveCount değişkenine aktarır
    *moveCount = count;
    return 1;
}

int initializePokemons(Type Types[], Move Moves[], int moveCount,
                       Pokemon **Pokemons, int *pokemonCount)
{
    if (Types == NULL || Moves == NULL ||
        Pokemons == NULL || pokemonCount == NULL) {
        printf("Error: Invalid pointer.\n");
        return 0;
    }

    // daha önce Pokemonlar için bellek ayrılıp ayrılmadığını kontrol eder
    if (*Pokemons != NULL) {
        printf("Error: Pokemons memory is already allocated.\n");
        return 0;
    }

    // dört farklı saldırı seçmek için yeterli saldırı olup olmadığını kontrol eder
    if (moveCount < 4) {
        printf("Error: Not enough moves.\n");
        return 0;
    }

    FILE *file = fopen("pokemon.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open pokemon.txt.\n");
        return 0;
    }

    // Pokemon sayısını hesaplar
    int count = countLines(file);

    if (count == -1) {
        printf("Error: Could not read pokemon.txt.\n");
        fclose(file);
        return 0;
    }

    // dosyanın boş olup olmadığını kontrol ediyor
    if (count == 0) {
        printf("Error: pokemon.txt is empty.\n");
        fclose(file);
        return 0;
    }

    // Pokemonlar için dinamik bellek ayırır
    *Pokemons = malloc(count * sizeof(Pokemon));

    if (*Pokemons == NULL) {
        printf("Error: Memory allocation failed.\n");
        fclose(file);
        return 0;
    }

    fclose(file);

    // dosyayı baştan okumak için tekrar açar
    file = fopen("pokemon.txt", "r");

    if (file == NULL) {
        printf("Error: Could not reopen pokemon.txt.\n");
        free(*Pokemons);
        *Pokemons = NULL;
        *pokemonCount = 0;
        return 0;
    }

    // Pokemon bilgilerini sırayla okur
    for (int i = 0; i < count; i++) {

        // dosyadan okunan tür isimlerini geçici olarak saklar
        char type1Name[32];
        char type2Name[32];

        // Pokemon bilgilerini dosyadan okur
        if (fscanf(file, "%31s %31s %31s %d %d %d %d %d %d",
                   (*Pokemons)[i].name, type1Name, type2Name,
                   &(*Pokemons)[i].maxHP, &(*Pokemons)[i].attack,
                   &(*Pokemons)[i].defense, &(*Pokemons)[i].spAtk,
                   &(*Pokemons)[i].spDef, &(*Pokemons)[i].speed) != 9) {

            printf("Error: Could not read Pokemon data at record %d.\n", i + 1);
            fclose(file);
            free(*Pokemons);
            *Pokemons = NULL;
            *pokemonCount = 0;
            return 0;
        }

        // Pokemon istatistiklerinin geçerli olup olmadığını kontrol eder
        if ((*Pokemons)[i].maxHP <= 0 || (*Pokemons)[i].attack < 0 ||
            (*Pokemons)[i].defense <= 0 || (*Pokemons)[i].spAtk < 0 ||
            (*Pokemons)[i].spDef <= 0 || (*Pokemons)[i].speed < 0) {

            printf("Error: Invalid stats for Pokemon '%s'.\n",
                   (*Pokemons)[i].name);

            fclose(file);
            free(*Pokemons);
            *Pokemons = NULL;
            *pokemonCount = 0;
            return 0;
        }

        // Pokemonun birinci türünü Types dizisinde arıyor
        int type1Index = findTypeIndex(Types, type1Name);

        // birinci tür bulunamadığında hata verir
        if (type1Index == -1) {
            printf("Error: Unknown type '%s' for Pokemon '%s'.\n",
                   type1Name, (*Pokemons)[i].name);

            fclose(file);
            free(*Pokemons);
            *Pokemons = NULL;
            *pokemonCount = 0;
            return 0;
        }

        // bulunan türü Pokemonun birinci türüne kopyalıyor
        (*Pokemons)[i].types[0] = Types[type1Index];

        // Pokemonun ikinci türünün olup olmadığını kontrol eder
        if (strcmp(type2Name, "-") == 0) {

            Type noneType = {0};

            strcpy(noneType.name, "None");

            // None türünün bütün hasar çarpanlarını 1 olarak ayarlar
            for (int j = 0; j < TYPE_COUNT; j++) {

                strcpy(noneType.effects[j].atkName, "None");
                strcpy(noneType.effects[j].defName, Types[j].name);
                noneType.effects[j].multiplier = 1.0;
            }

            strcpy(noneType.effects[TYPE_COUNT].atkName, "None");
            strcpy(noneType.effects[TYPE_COUNT].defName, "None");
            noneType.effects[TYPE_COUNT].multiplier = 1.0;

            // None türünü Pokemonun ikinci türüne kopyalar
            (*Pokemons)[i].types[1] = noneType;
        }
        else {

            int type2Index = findTypeIndex(Types, type2Name);

            if (type2Index == -1) {
                printf("Error: Unknown type '%s' for Pokemon '%s'.\n",
                       type2Name, (*Pokemons)[i].name);

                fclose(file);
                free(*Pokemons);
                *Pokemons = NULL;
                *pokemonCount = 0;
                return 0;
            }

            (*Pokemons)[i].types[1] = Types[type2Index];
        }

              (*Pokemons)[i].currentHP = (*Pokemons)[i].maxHP;

        
        int selectedIndices[4];

        // Pokemona rastgele dört saldırı atar
        for (int j = 0; j < 4; j++) {

            int randomIndex;
            int duplicate;

            do {
                randomIndex = rand() % moveCount;

                duplicate = 0;

                // tek amacı yeni gelen sayıyı daha önce seçtiğimiz sayılarla karşılaştırmak.
                for (int k = 0; k < j; k++) {

                    if (selectedIndices[k] == randomIndex) {
                        duplicate = 1;
                        break;
                    }
                }

            } while (duplicate == 1);

            // tekrar olmadığı kesinleşen saldırının indeksini saklar
            selectedIndices[j] = randomIndex;

            (*Pokemons)[i].moves[j] = Moves[randomIndex];
        }
    }

    
    fclose(file);

    // hesaplanan Pokemon sayısını pokemonCount değişkenine aktarır
    *pokemonCount = count;

    return 1;
}

int initialize(Type Types[], Move **Moves, int *moveCount, Pokemon **Pokemons, int *pokemonCount,
               Player *p1, Player *p2)
{
    if (Types == NULL || Moves == NULL || moveCount == NULL ||Pokemons == NULL || pokemonCount == NULL ||
        p1 == NULL || p2 == NULL) {

        printf("Error: Invalid pointer.\n");
        return 0;
    }
// daha once bellek ayrilip ayrilmadigini kontrol eder
if (*Moves != NULL || *Pokemons != NULL) {
    printf("Error: Memory is already allocated.\n");
    return 0;
}
    // oyuncunun oyunu her yeniden başlattığında farklı pokemonlarla ve farklı saldırılarla karşılaşmasını sağlamak icin
    srand((unsigned int)time(NULL));

    // pokemon turlerini baslatir
    if (initializeTypes(Types) == 0) {
        return 0;
    }

    // saldiri bilgilerini baslatır
    if (initializeMoves(Types, Moves, moveCount) == 0) {
        return 0;
    }

    // pokemon bilgilerini baslatır
    if (initializePokemons(Types, *Moves, *moveCount,
                           Pokemons, pokemonCount) == 0) {
        free(*Moves);
        *Moves = NULL;
        *moveCount = 0;
        return 0;
    }


strcpy(p1->name, "Player 1");
strcpy(p2->name, "Player 2");

// alti farkli pokemon secmek icin yeterli pokemon olup olmadigini kontrol eder
if (*pokemonCount < 6) {
    printf("Error: Not enough Pokemons.\n");

    free(*Pokemons);
    *Pokemons = NULL;
    *pokemonCount = 0;

    free(*Moves);
    *Moves = NULL;
    *moveCount = 0;

    return 0;
}

    // player1 icin secilen Pokemon indekslerini saklar
    int selectedIndices1[6];

    //oyuncuya rastgele alti Pokemon atar
    for (int i = 0; i < 6; i++) {

        int randomIndex;
        int duplicate;

        do {
            randomIndex = rand() % (*pokemonCount);
            duplicate = 0;

            // daha once secilen Pokemon indekslerini kontrol eder
            for (int j = 0; j < i; j++) {

                if (selectedIndices1[j] == randomIndex) {
                    duplicate = 1;
                    break;
                }
            }
        } while (duplicate == 1);

        selectedIndices1[i] = randomIndex;
        p1->Pokemons[i] = (*Pokemons)[randomIndex];
    }

    
    int selectedIndices2[6];

    for (int i = 0; i < 6; i++) {

        int randomIndex;
        int duplicate;

        do {
            randomIndex = rand() % (*pokemonCount);
            duplicate = 0;

            
            for (int j = 0; j < i; j++) {

                if (selectedIndices2[j] == randomIndex) {
                    duplicate = 1;
                    break;
                }
            }
        } while (duplicate == 1);

        selectedIndices2[i] = randomIndex;
        p2->Pokemons[i] = (*Pokemons)[randomIndex];
    }

// oyuncularin aktif Pokemonlarini belirler
p1->currentIndex = 1;
p2->currentIndex = 1;

// oyuncularin baslangic konumlarini belirler
p1->position.x = 0;
p1->position.y = 4;

p2->position.x = 9;
p2->position.y = 4;


    return 1;
}

void freeMemory(Move *Moves, Pokemon *Pokemons)
{
    free(Moves);
    free(Pokemons);
}