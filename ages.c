#include <stdio.h>
#include <stdlib.h>
#include "ages.h"
#include "saisie.h"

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
    Age *liste = NULL;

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
                annee = annee * 10 + (ligne[i] - '0'); // annee = annee * 10 + (ligne[i] - '0');   /   "2005" : 2 -> 20 -> 200 -> 2005 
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

        if (type >= 1 && type <= 3 && genre >= 1 && genre <= 2 && age >= 0 && age <= 120) {// verifie que le type est entre 1 et 3  et que l'age est entre 0 et 120
            liste = insererVictime(liste, age, type, genre);
        }
    }

    int choix = -1;
    int filtreType;
    int filtreGenre;

    while (choix != 0) {
        effacerEcran();
        printf("\033[1m");                                       
        printf("╔══════════════════════════════╗\n");            
        printf("║           AGE_DATA           ║\n");            
        printf("║      Pyramide des ages       ║\n");            
        printf("╚══════════════════════════════╝\n\n");          
        printf("\033[0m");                                       
                                                                 
        printf("  1 - Pyramide par genre\n");                    
        printf("  2 - Pyramide par type\n");                     
        printf("  0 - Quitter\n\n");                             
        printf("  Votre choix : ");                              
        choix = lireEntier();

        if (choix == 1 || choix == 2) {
            printf("\n  Filtre type (0 tous, 1 conducteur, 2 passager, 3 pieton) : ");   
            filtreType = lireEntier();
            printf("  Filtre genre (0 tous, 1 homme, 2 femme) : ");                      
            filtreGenre = lireEntier();
            printf("\n");                                                                

            if (filtreType < 0 || filtreType > 3 || filtreGenre < 0 || filtreGenre > 2) {
                printf("\033[31m  Erreur : filtre invalide\033[0m\n");                   
            } else {
                afficherPyramide(liste, choix, filtreType, filtreGenre);
            }
            attendreEntree();
        } else if (choix != 0) {
            printf("\n\033[31m  Erreur : choix invalide\033[0m\n");
            attendreEntree();
        }
    }

    libererListe(liste);
}

Age *insererVictime(Age *tete, int age, int type, int genre)
{
    Age *precedent = NULL;
    Age *courant = tete;

    while (courant != NULL && courant->age < age) { // on parcours la pile jusqua arrive a lage exact
        precedent = courant;
        courant = courant->suivant;
    }

    if (courant == NULL || courant->age != age) { //on a 2 conditions la premiere courant==NULL alors on creer lage parceque
        Age *nouveau = creerAge(age);               //l existe pas, et le deuxieme cas c si on arrive a un age qui existe mais qui ne correspond pas au notre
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

Age *creerAge(int age)
{
    Age *nouveau = malloc(sizeof(Age));//    on creer un age 
    int t;
    int g;

    if (nouveau == NULL) {
        printf("Erreur : memoire insuffisante\n");              
        exit(1);
    }

    nouveau->age = age;
    for (t = 0; t < 3; t++) {
        for (g = 0; g < 2; g++) {
            nouveau->compteur[t][g] = 0;  // on initialise tout a 0 dans  le tableau en 2d avec le type et age
        }
    }
    nouveau->suivant = NULL;

    return nouveau;
}

void afficherPyramide(Age *tete, int choix, int filtreType, int filtreGenre)
{
    Age *courant;
    int total = 0;
    int maximum = 0;
    int nb;
    int longueur;
    int j;
    int hommes;
    int femmes;
    int conducteurs;
    int passagers;
    int pietons;

    courant = tete;
    while (courant != NULL) {
        nb = compterVictimes(courant, filtreType, filtreGenre);  //ici on cherche le nombre de victime correspondant au critere de filtre pour chaque age
        total = total + nb;
        if (nb > maximum) {
            maximum = nb;
        }
        courant = courant->suivant;
    }

    if (total == 0) {
        printf("Aucune victime pour ces filtres\n");
        return;
    }

    courant = tete;
    while (courant != NULL) {
        nb = compterVictimes(courant, filtreType, filtreGenre);

        if (nb > 0) {
            printf("%3d ans | ", courant->age);

            longueur = nb * 50 / maximum;
            printf("\033[32m");                       
            for (j = 0; j < longueur; j++) {
                printf("#");
            }
            printf("\033[0m");                        

            printf(" %.2f %%", nb * 100.0 / total);

            if (choix == 1) {
                hommes = 0;
                femmes = 0;
                if (filtreGenre != 2) {
                    hommes = compterVictimes(courant, filtreType, 1);
                }
                if (filtreGenre != 1) {
                    femmes = compterVictimes(courant, filtreType, 2);
                }
                printf("  (hommes : %d, femmes : %d)", hommes, femmes);
            } else {
                conducteurs = 0;
                passagers = 0;
                pietons = 0;
                if (filtreType == 0 || filtreType == 1) {
                    conducteurs = compterVictimes(courant, 1, filtreGenre);
                }
                if (filtreType == 0 || filtreType == 2) {
                    passagers = compterVictimes(courant, 2, filtreGenre);
                }
                if (filtreType == 0 || filtreType == 3) {
                    pietons = compterVictimes(courant, 3, filtreGenre);
                }
                printf("  (conducteurs : %d, passagers : %d, pietons : %d)", conducteurs, passagers, pietons);
            }
            printf("\n");
        }
        courant = courant->suivant;
    }

    printf("Total : %d victimes\n", total);
}

int compterVictimes(Age *chainon, int filtreType, int filtreGenre)
{
    int total = 0;
    int t;
    int g;

    for (t = 0; t < 3; t++) {
        for (g = 0; g < 2; g++) {
            if ((filtreType == 0 || t == filtreType - 1) && (filtreGenre == 0 || g == filtreGenre - 1)) {
                total = total + chainon->compteur[t][g];
            }
        }
    }

    return total;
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
