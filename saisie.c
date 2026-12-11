#include <stdio.h>
#include "saisie.h"

int lireEntier(void)

{
    int nombre;
    int resultat;
    int c;

    resultat = scanf("%d", &nombre);

    if (resultat == EOF) {
        return 0;
    }

    c = getchar();

    if (c != '\n' && c != EOF) {
        resultat = 0;
    }

    while (c != '\n' && c != EOF) {
        c = getchar();
    }

    if (resultat != 1) {
        return -1;
    }

    return nombre;
}

void effacerEcran(void)
{
    printf("\033[H\033[2J\033[3J");
}

void attendreEntree(void)
{
    int c;

    printf("\n  Appuyez sur Entree pour continuer...");
    c = getchar();
    while (c != '\n' && c != EOF) {
        c = getchar();
    }
}