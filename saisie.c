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

    if (resultat != 1) {
        c = getchar();
        while (c != '\n' && c != EOF) {
            c = getchar();
        }
        return -1;
    }

    return nombre;
}
