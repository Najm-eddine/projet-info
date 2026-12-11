#include <stdio.h>
#include <stdlib.h>
#include "annees.h"
#include "saisie.h"

void traitementAnnees(FILE *fichier)
{
    StatAnnee annees[20];
    char ligne[1000];
    int i;
    int colonne;
    int annee;
    int idAccident;
    int gravite;
    char *dejaVu;

    // un accident a une ligne par victime, dejaVu sert a ne le compter qu'une fois
    // une case par annee et par numero (20 x 100000), toutes a 0 au depart puis mise a 1 quand l'accident est compte
    dejaVu = malloc(20 * 100000);
    if (dejaVu == NULL) {
        printf("Erreur : memoire insuffisante\n");
        exit(1);
    }
    for (i = 0; i < 20 * 100000; i++) {
        dejaVu[i] = 0;
    }

    // les 20 annees commencent avec tous leurs compteurs a 0
    for (i = 0; i < 20; i++) {
        annees[i].nbAccidents = 0;
        annees[i].nbIndemnes = 0;
        annees[i].nbTues = 0;
        annees[i].nbBlessesGraves = 0;
        annees[i].nbBlessesLegers = 0;
    }

    // on saute la 1ere ligne (les noms des colonnes)
    fgets(ligne, 1000, fichier);

    // on lit le fichier ligne par ligne (une ligne = une victime)
    while (fgets(ligne, 1000, fichier) != NULL) {
        colonne = 1;
        annee = 0;
        idAccident = 0;
        gravite = 0;
        i = 0;

        // on lit la ligne caractere par caractere, chaque ';' fait passer a la colonne suivante
        // on garde l'annee (colonne 1), le numero d'accident (colonne 2) et la gravite (colonne 6)
        while (ligne[i] != '\0' && ligne[i] != '\n') {
            if (ligne[i] == ';') {
                colonne++;
            } else if (colonne == 1) {
                annee = annee * 10 + (ligne[i] - '0');
            } else if (colonne == 2) {
                idAccident = idAccident * 10 + (ligne[i] - '0');
            } else if (colonne == 6) {
                gravite = gravite * 10 + (ligne[i] - '0');
            }
            i++;
        }

        // on ignore les annees hors 2005-2024, indice = case du tableau (2005 -> 0, 2024 -> 19)
        if (annee >= 2005 && annee <= 2024) {
            int indice = annee - 2005;

            // premiere fois qu'on voit cet accident : on le compte et on le marque
            if (idAccident >= 0 && idAccident < 100000 && dejaVu[indice * 100000 + idAccident] == 0) {
                dejaVu[indice * 100000 + idAccident] = 1;
                annees[indice].nbAccidents++;
            }

            // chaque victime est comptee selon sa gravite : 1 indemne, 2 tue, 3 blesse grave, 4 blesse leger
            if (gravite == 1) {
                annees[indice].nbIndemnes++;
            } else if (gravite == 2) {
                annees[indice].nbTues++;
            } else if (gravite == 3) {
                annees[indice].nbBlessesGraves++;
            } else if (gravite == 4) {
                annees[indice].nbBlessesLegers++;
            }
        }
    }

    // dejaVu ne sert plus apres la lecture, on le libere tout de suite
    free(dejaVu);

    int choix=-1;

    // menu : l'utilisateur tape une annee et on affiche ses stats, 0 pour quitter
    while (choix != 0) {
        effacerEcran();
        // titre du menu en gras : \033[1m active le gras, \033[0m remet le texte normal
        printf("\033[1m");
        printf("╔══════════════════════════════╗\n");
        printf("║          YEAR_DATA           ║\n");
        printf("║    Statistiques par annee    ║\n");
        printf("╚══════════════════════════════╝\n\n");
        printf("\033[0m");

        printf("  Annee (0 pour quitter) : ");
        choix = lireEntier();

        if (choix >= 2005 && choix <= 2024) {
            int indice = choix - 2005;

            printf("\n  Annee %d\n", choix);
            printf("  ------------------------\n");
            printf("  Accidents       : %6d\n", annees[indice].nbAccidents);
            printf("  Indemnes        : %6d\n", annees[indice].nbIndemnes);
            printf("  Tues            : %6d\n", annees[indice].nbTues);
            printf("  Blesses graves  : %6d\n", annees[indice].nbBlessesGraves);
            printf("  Blesses legers  : %6d\n", annees[indice].nbBlessesLegers);
            attendreEntree();
        } else if (choix != 0) {
            // \033[31m ecrit le message en rouge, \033[0m remet la couleur normale
            printf("\n\033[31m  Erreur : annee invalide\033[0m\n");
            attendreEntree();
        }
    }
}
