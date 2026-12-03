#include <stdio.h>
#include <string.h>
#include "init.h"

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