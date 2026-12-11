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

    // on saute la 1ere ligne (les noms des colonnes)
    fgets(ligne, 1000, fichier);

    // on lit le fichier ligne par ligne (une ligne = une victime)
    while (fgets(ligne, 1000, fichier) != NULL) {
        colonne = 1;
        annee = 0;
        type = 0;
        genre = 0;
        naissance = 0;
        i = 0;

        // on lit la ligne caractere par caractere, chaque ';' fait passer a la colonne suivante
        // les chiffres sont convertis a la main : "2005" -> 2 -> 20 -> 200 -> 2005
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

        // age de la victime l'annee de l'accident
        age = annee - naissance;

        // on ignore les lignes incompletes ou fausses : type 1 a 3, genre 1 ou 2, age entre 0 et 120
        if (type >= 1 && type <= 3 && genre >= 1 && genre <= 2 && age >= 0 && age <= 120) {
            liste = insererVictime(liste, age, type, genre);
        }
    }

    int choix = -1;
    int filtreType;
    int filtreGenre;

    // menu : on recommence tant que l'utilisateur ne tape pas 0
    while (choix != 0) {
        effacerEcran();
        // titre du menu en gras : \033[1m active le gras, \033[0m remet le texte normal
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

        // on demande les filtres puis on affiche la pyramide (0 dans un filtre = tout le monde)
        if (choix == 1 || choix == 2) {
            printf("\n  Filtre type (0 tous, 1 conducteur, 2 passager, 3 pieton) : ");   
            filtreType = lireEntier();
            printf("  Filtre genre (0 tous, 1 homme, 2 femme) : ");                      
            filtreGenre = lireEntier();
            printf("\n");                                                                

            if (filtreType < 0 || filtreType > 3 || filtreGenre < 0 || filtreGenre > 2) {
                // \033[31m ecrit le message en rouge, \033[0m remet la couleur normale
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

    // on libere la liste avant de quitter
    libererListe(liste);
}

Age *insererVictime(Age *tete, int age, int type, int genre)
{
    Age *precedent = NULL;
    Age *courant = tete;

    // la liste est triee par age croissant : on avance jusqu'au premier age >= celui de la victime
    while (courant != NULL && courant->age < age) {
        precedent = courant;
        courant = courant->suivant;
    }

    // l'age n'existe pas encore (fin de liste ou age plus grand) : on cree un chainon entre precedent et courant
    if (courant == NULL || courant->age != age) {
        Age *nouveau = creerAge(age);
        nouveau->suivant = courant;

        // si precedent vaut NULL on insere au debut, donc la tete de la liste change
        if (precedent == NULL) {
            tete = nouveau;
        } else {
            precedent->suivant = nouveau;
        }
        courant = nouveau;
    }

    // on compte la victime dans la case de son type et de son genre (-1 car le tableau commence a 0)
    courant->compteur[type - 1][genre - 1]++;

    return tete;
}

Age *creerAge(int age)
{
    // on alloue le chainon, et on arrete le programme si il n'y a plus de memoire
    Age *nouveau = malloc(sizeof(Age));
    int t;
    int g;

    if (nouveau == NULL) {
        printf("Erreur : memoire insuffisante\n");              
        exit(1);
    }

    nouveau->age = age;
    // aucune victime au depart : les 6 compteurs (3 types x 2 genres) a 0
    for (t = 0; t < 3; t++) {
        for (g = 0; g < 2; g++) {
            nouveau->compteur[t][g] = 0;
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

    // 1er passage : le total (pour les pourcentages) et le plus grand nombre (pour la taille des barres)
    courant = tete;
    while (courant != NULL) {
        nb = compterVictimes(courant, filtreType, filtreGenre);
        total = total + nb;
        if (nb > maximum) {
            maximum = nb;
        }
        courant = courant->suivant;
    }

    // rien a afficher, et on evite une division par 0 plus bas
    if (total == 0) {
        printf("Aucune victime pour ces filtres\n");
        return;
    }

    // 2e passage : une ligne par age qui a au moins une victime
    courant = tete;
    while (courant != NULL) {
        nb = compterVictimes(courant, filtreType, filtreGenre);

        if (nb > 0) {
            printf("%3d ans | ", courant->age);

            // l'age le plus touche a une barre de 50 #, les autres sont a l'echelle
            longueur = nb * 50 / maximum;
            // la barre est en vert, on remet la couleur normale juste apres
            printf("\033[32m");                       
            for (j = 0; j < longueur; j++) {
                printf("#");
            }
            printf("\033[0m");                        

            printf(" %.2f %%", nb * 100.0 / total);

            // en fin de ligne, le detail par genre (choix 1) ou par type (choix 2)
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

    // on additionne les cases qui correspondent aux filtres (filtre a 0 = on prend tout)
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
        // on garde l'adresse du suivant avant le free, sinon on ne peut plus avancer dans la liste
        suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}
