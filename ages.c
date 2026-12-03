#include <stdio.h>
#include <stdlib.h>
#include "ages.h"

Age *creerAge(int age)
{
    Age *nouveau = malloc(sizeof(Age));
    int t;
    int g;

    if (nouveau == NULL) {
        printf("Erreur : memoire insuffisante\n");
        exit(1);
    }

    nouveau->age = age;
    for (t = 0; t < 3; t++) {
        for (g = 0; g < 2; g++) {
            nouveau->compteur[t][g] = 0;
        }
    }
    nouveau->suivant = NULL;

    return nouveau;
}

Age *insererVictime(Age *tete, int age, int type, int genre)
{
    Age *precedent = NULL;
    Age *courant = tete;

    while (courant != NULL && courant->age < age) {
        precedent = courant;
        courant = courant->suivant;
    }

    if (courant == NULL || courant->age != age) {
        Age *nouveau = creerAge(age);
        nouveau->suivant = courant;

        if (precedent == NULL) {
            tete = nouveau;
        } else {
            precedent->suivant = nouveau;
        }
        courant = nouveau;
    }

    courant->compteur[type - 1][genre - 1]++;

    return tete;
}

void libererListe(Age *tete)
{
    Age *suivant;

    while (tete != NULL) {
        suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}

void traitementAges(FILE *fichier)
{
    char ligne[1000];
    int i;
    int colonne;
    int annee;
    int type;
    int genre;
    int naissance;
    int age;
    int t;
    int g;
    int total;
    Age *liste = NULL;
    Age *courant;

    fgets(ligne, 1000, fichier);

    while (fgets(ligne, 1000, fichier) != NULL) {
        colonne = 1;
        annee = 0;
        type = 0;
        genre = 0;
        naissance = 0;
        i = 0;

        while (ligne[i] != '\0' && ligne[i] != '\n') {
            if (ligne[i] == ';') {
                colonne++;
            } else if (colonne == 1) {
                annee = annee * 10 + (ligne[i] - '0');
            } else if (colonne == 5) {
                type = type * 10 + (ligne[i] - '0');
            } else if (colonne == 7) {
                genre = genre * 10 + (ligne[i] - '0');
            } else if (colonne == 8) {
                naissance = naissance * 10 + (ligne[i] - '0');
            }
            i++;
        }

        age = annee - naissance;

        if (type >= 1 && type <= 3 && genre >= 1 && genre <= 2 && age >= 0 && age <= 120) {
            liste = insererVictime(liste, age, type, genre);
        }
    }

    courant = liste;
    while (courant != NULL) {
        total = 0;
        for (t = 0; t < 3; t++) {
            for (g = 0; g < 2; g++) {
                total = total + courant->compteur[t][g];
            }
        }
        printf("%d ans : %d victimes\n", courant->age, total);
        courant = courant->suivant;
    }

    libererListe(liste);
}
