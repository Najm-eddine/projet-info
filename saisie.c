#include <stdio.h>
#include "saisie.h"

// lit un entier au clavier : renvoie le nombre, -1 si la saisie est invalide, 0 si l'entree est fermee (EOF)
int lireEntier(void)

{
    int nombre;
    int resultat;
    int c;

    resultat = scanf("%d", &nombre);

    if (resultat == EOF) {
        return 0;
    }

    // juste apres le nombre on doit trouver Entree, sinon c'est une saisie comme "12abc" et on la refuse
    c = getchar();

    if (c != '\n' && c != EOF) {
        resultat = 0;
    }

    // on vide le reste de la ligne, sinon les lettres restent dans le buffer et le prochain scanf echoue en boucle
    while (c != '\n' && c != EOF) {
        c = getchar();
    }

    if (resultat != 1) {
        return -1;
    }

    return nombre;
}

// efface le terminal et remet le curseur en haut (codes ANSI)
void effacerEcran(void)
{
    printf("\033[H\033[2J\033[3J");
}

// met en pause jusqu'a ce qu'on appuie sur Entree, pour laisser le temps de lire le resultat
void attendreEntree(void)
{
    int c;

    printf("\n  Appuyez sur Entree pour continuer...");
    c = getchar();
    while (c != '\n' && c != EOF) {
        c = getchar();
    }
}
