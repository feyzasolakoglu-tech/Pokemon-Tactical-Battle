#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "init.h"
#include <limits.h>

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
            if (fscanf(file, "%31s %lf",
                       Types[i].effects[j].defName,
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