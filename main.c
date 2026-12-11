#include "main.h"

int main(int argc, char *argv[])
{
    if (argc != 3) {
        printf("Erreur : nombre d'arguments incorrect\n");
        return 1;
    }

    FILE *fichier = fopen(argv[2], "r");

    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier %s\n", argv[2]);
        return 1;
    }

    char entete[1000];

    if (fgets(entete, 1000, fichier) == NULL) {
        printf("Erreur : le fichier %s est vide\n", argv[2]);
        fclose(fichier);
        return 1;
    }

    if (strncmp(entete, "year;collision_id;vehicle_id;location;user_type;severity;gender;birth_year;purpose", 82) != 0) {
        printf("Erreur : le fichier %s n'a pas le bon format\n", argv[2]);
        fclose(fichier);
        return 1;
    }

    rewind(fichier);

    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        traitementAnnees(fichier);
    } else if (strcmp(argv[1], "AGE_DATA") == 0) {
        traitementAges(fichier);
    } else if (strcmp(argv[1], "CRASH_DATA") == 0) {
        traitementAccidents(fichier);
    } else {
        printf("Erreur : mode inconnu\n");
        fclose(fichier);
        return 1;
    }

    fclose(fichier);
    return 0;
}
