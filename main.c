#include "main.h"

int main(int argc, char *argv[])
{
    // argc doit valoir 3 : le nom du programme, le mode (YEAR_DATA, AGE_DATA ou CRASH_DATA) et le fichier csv
    if (argc != 3) {
        printf("Erreur : nombre d'arguments incorrect\n");
        return 1;
    }

    // ouverture du fichier en lecture, fopen renvoie NULL si il existe pas
    FILE *fichier = fopen(argv[2], "r");

    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier %s\n", argv[2]);
        return 1;
    }

    // on lit la 1ere ligne pour verifier que c'est bien un fichier d'accidents (memes noms de colonnes)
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

    // on revient au debut du fichier, sinon le fgets du debut de chaque mode sauterait la 1ere victime
    rewind(fichier);

    // strcmp renvoie 0 si les deux textes sont identiques : on lance le mode demande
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
