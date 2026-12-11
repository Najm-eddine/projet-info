#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "accidents.h"
#include "saisie.h"

Accident *creerAccident(long long cle)
{
    // nouveau noeud : une feuille sans fils et sans vehicule pour l'instant
    Accident *nouveau = malloc(sizeof(Accident));

    if (nouveau == NULL) {
        printf("Erreur : memoire insuffisante\n");
        exit(1);
    }

    nouveau->cle = cle;
    nouveau->vehicules = NULL;
    nouveau->equilibre = 0;
    nouveau->gauche = NULL;
    nouveau->droite = NULL;

    return nouveau;
}

// max et min de deux entiers, pour recalculer les equilibres dans les rotations
int maximum(int a, int b)
{
    if (a > b) {
        return a;
    }
    return b;
}

int minimum(int a, int b)
{
    if (a < b) {
        return a;
    }
    return b;
}

Accident *rotationGauche(Accident *a)
{
    // le fils droit (pivot) remonte a la place de a, et a devient son fils gauche
    Accident *pivot = a->droite;
    int eqA = a->equilibre;
    int eqP = pivot->equilibre;

    a->droite = pivot->gauche;
    pivot->gauche = a;

    // on recalcule les equilibres de a et du pivot a partir des anciennes valeurs (eqA et eqP)
    a->equilibre = eqA - maximum(eqP, 0) - 1;
    pivot->equilibre = minimum(minimum(eqA - 2, eqA + eqP - 2), eqP - 1);

    return pivot;
}

Accident *rotationDroite(Accident *a)
{
    // pareil que rotationGauche dans l'autre sens : le fils gauche remonte
    Accident *pivot = a->gauche;
    int eqA = a->equilibre;
    int eqP = pivot->equilibre;

    a->gauche = pivot->droite;
    pivot->droite = a;

    a->equilibre = eqA - minimum(eqP, 0) + 1;
    pivot->equilibre = maximum(maximum(eqA + 2, eqA + eqP + 2), eqP + 1);

    return pivot;
}

// quand le fils penche de l'autre cote, une simple rotation ne suffit pas : on tourne d'abord le fils, puis le noeud
Accident *doubleRotationGauche(Accident *a)
{
    a->droite = rotationDroite(a->droite);
    return rotationGauche(a);
}

Accident *doubleRotationDroite(Accident *a)
{
    a->gauche = rotationGauche(a->gauche);
    return rotationDroite(a);
}

Accident *equilibrerAVL(Accident *a)
{
    // 2 = trop lourd a droite, -2 = trop lourd a gauche
    // si le fils penche du meme cote, une rotation simple suffit, sinon il faut une double
    if (a->equilibre >= 2) {
        if (a->droite->equilibre >= 0) {
            return rotationGauche(a);
        } else {
            return doubleRotationGauche(a);
        }
    } else if (a->equilibre <= -2) {
        if (a->gauche->equilibre <= 0) {
            return rotationDroite(a);
        } else {
            return doubleRotationDroite(a);
        }
    }
    return a;
}

Accident *insererAVL(Accident *a, long long cle, int *h)
{
    // *h dit au noeud du dessus si la hauteur a augmente (1) ou pas (0)
    // place vide : on cree l'accident ici, la hauteur augmente
    if (a == NULL) {
        *h = 1;
        return creerAccident(cle);
    }

    // on descend a gauche ou a droite, a gauche *h devient negatif car equilibre = droite - gauche
    // si la cle existe deja, l'accident est deja dans l'arbre et on ne change rien
    if (cle < a->cle) {
        a->gauche = insererAVL(a->gauche, cle, h);
        *h = -*h;
    } else if (cle > a->cle) {
        a->droite = insererAVL(a->droite, cle, h);
    } else {
        *h = 0;
        return a;
    }

    // la hauteur a change : on met a jour l'equilibre et on reequilibre si besoin
    // si l'equilibre revient a 0, la hauteur de ce noeud n'a pas bouge et ca s'arrete la
    if (*h != 0) {
        a->equilibre = a->equilibre + *h;
        a = equilibrerAVL(a);
        if (a->equilibre == 0) {
            *h = 0;
        } else {
            *h = 1;
        }
    }

    return a;
}

Accident *rechercherAVL(Accident *a, long long cle)
{
    // cles plus petites a gauche, plus grandes a droite, renvoie NULL si l'accident n'existe pas
    while (a != NULL && a->cle != cle) {
        if (cle < a->cle) {
            a = a->gauche;
        } else {
            a = a->droite;
        }
    }
    return a;
}

Vehicule *trouverVehicule(Accident *accident, char id[], int trajet, int type)
{
    Vehicule *courant = accident->vehicules;
    Vehicule *dernier = NULL;
    Vehicule *nouveau;

    // si le vehicule est deja dans l'accident on le renvoie
    // on met a jour son trajet si c'est le conducteur (type 1) ou si le trajet n'etait pas encore connu
    while (courant != NULL) {
        if (strcmp(courant->id, id) == 0) {
            if (type == 1 && trajet != 0) {
                courant->trajet = trajet;
            } else if (courant->trajet == 0) {
                courant->trajet = trajet;
            }
            return courant;
        }
        dernier = courant;
        courant = courant->suivant;
    }

    // vehicule pas trouve : on le cree et on l'ajoute a la fin de la liste
    nouveau = malloc(sizeof(Vehicule));
    if (nouveau == NULL) {
        printf("Erreur : memoire insuffisante\n");
        exit(1);
    }

    strcpy(nouveau->id, id);
    nouveau->trajet = trajet;
    nouveau->victimes = NULL;
    nouveau->suivant = NULL;

    if (dernier == NULL) {
        accident->vehicules = nouveau;
    } else {
        dernier->suivant = nouveau;
    }

    return nouveau;
}

void ajouterVictime(Vehicule *vehicule, int age, int genre, int gravite, int type)
{
    Victime *nouvelle = malloc(sizeof(Victime));
    Victime *courant;

    if (nouvelle == NULL) {
        printf("Erreur : memoire insuffisante\n");
        exit(1);
    }

    nouvelle->age = age;
    nouvelle->genre = genre;
    nouvelle->gravite = gravite;
    nouvelle->type = type;
    nouvelle->suivant = NULL;

    // on ajoute la victime a la fin de la liste, pour garder l'ordre du fichier
    if (vehicule->victimes == NULL) {
        vehicule->victimes = nouvelle;
    } else {
        courant = vehicule->victimes;
        while (courant->suivant != NULL) {
            courant = courant->suivant;
        }
        courant->suivant = nouvelle;
    }
}

void afficherAccident(Accident *accident)
{
    Vehicule *vehicule = accident->vehicules;
    Victime *victime;

    // pour chaque vehicule de l'accident, on affiche son trajet puis ses victimes
    while (vehicule != NULL) {
        printf("\n  Vehicule %s - trajet : ", vehicule->id);
        if (vehicule->trajet == 1) {
            printf("domicile - travail\n");
        } else if (vehicule->trajet == 2) {
            printf("domicile - ecole\n");
        } else if (vehicule->trajet == 3) {
            printf("courses\n");
        } else if (vehicule->trajet == 4) {
            printf("deplacement professionnel\n");
        } else if (vehicule->trajet == 5) {
            printf("loisirs\n");
        } else if (vehicule->trajet >= 6) {
            printf("autre\n");
        } else {
            printf("non renseigne\n");
        }

        // une ligne par victime : type, age, genre et gravite
        victime = vehicule->victimes;
        while (victime != NULL) {
            printf("     - ");

            if (victime->type == 1) {
                printf("conducteur");
            } else if (victime->type == 2) {
                printf("passager");
            } else if (victime->type == 3) {
                printf("pieton");
            } else {
                printf("type inconnu");
            }

            if (victime->age >= 0) {
                printf(", %d ans", victime->age);
            } else {
                printf(", age inconnu");
            }

            if (victime->genre == 1) {
                printf(", homme");
            } else if (victime->genre == 2) {
                printf(", femme");
            } else {
                printf(", genre inconnu");
            }

            if (victime->gravite == 1) {
                printf(", indemne\n");
            } else if (victime->gravite == 2) {
                printf(", tue\n");
            } else if (victime->gravite == 3) {
                printf(", blesse grave\n");
            } else if (victime->gravite == 4) {
                printf(", blesse leger\n");
            } else {
                printf(", gravite inconnue\n");
            }

            victime = victime->suivant;
        }
        vehicule = vehicule->suivant;
    }
}

void libererAVL(Accident *a)
{
    Vehicule *vehicule;
    Vehicule *vehiculeSuivant;
    Victime *victime;
    Victime *victimeSuivante;

    if (a == NULL) {
        return;
    }

    // on libere d'abord les deux fils, puis les victimes et les vehicules de ce noeud, et le noeud en dernier
    libererAVL(a->gauche);
    libererAVL(a->droite);

    vehicule = a->vehicules;
    while (vehicule != NULL) {
        victime = vehicule->victimes;
        while (victime != NULL) {
            victimeSuivante = victime->suivant;
            free(victime);
            victime = victimeSuivante;
        }
        vehiculeSuivant = vehicule->suivant;
        free(vehicule);
        vehicule = vehiculeSuivant;
    }

    free(a);
}

void traitementAccidents(FILE *fichier)
{
    char ligne[1000];
    char idVehicule[8];
    int i;
    int k;
    int colonne;
    int annee;
    int idAccident;
    int type;
    int gravite;
    int genre;
    int naissance;
    int trajet;
    int age;
    int h;
    long long cle;
    Accident *racine = NULL;
    Accident *accident;
    Vehicule *vehicule;

    // on saute la 1ere ligne (les noms des colonnes)
    fgets(ligne, 1000, fichier);

    // on lit le fichier ligne par ligne (une ligne = une victime)
    while (fgets(ligne, 1000, fichier) != NULL) {
        colonne = 1;
        annee = 0;
        idAccident = 0;
        type = 0;
        gravite = 0;
        genre = 0;
        naissance = 0;
        trajet = 0;
        k = 0;
        i = 0;

        // on lit la ligne caractere par caractere, chaque ';' fait passer a la colonne suivante
        // l'id du vehicule est garde en texte, 7 caracteres max pour ne pas deborder du tableau
        while (ligne[i] != '\0' && ligne[i] != '\n') {
            if (ligne[i] == ';') {
                colonne++;
            } else if (colonne == 1) {
                annee = annee * 10 + (ligne[i] - '0');
            } else if (colonne == 2) {
                idAccident = idAccident * 10 + (ligne[i] - '0');
            } else if (colonne == 3) {
                if (k < 7) {
                    idVehicule[k] = ligne[i];
                    k++;
                }
            } else if (colonne == 5) {
                type = type * 10 + (ligne[i] - '0');
            } else if (colonne == 6) {
                gravite = gravite * 10 + (ligne[i] - '0');
            } else if (colonne == 7) {
                genre = genre * 10 + (ligne[i] - '0');
            } else if (colonne == 8) {
                naissance = naissance * 10 + (ligne[i] - '0');
            } else if (colonne == 9) {
                trajet = trajet * 10 + (ligne[i] - '0');
            }
            i++;
        }
        // on termine la chaine de l'id
        idVehicule[k] = '\0';

        // age de la victime, -1 si il est incoherent (il sera affiche "age inconnu")
        age = annee - naissance;
        if (age < 0 || age > 120) {
            age = -1;
        }

        // un meme numero peut revenir sur plusieurs annees, donc la cle colle l'annee devant le numero
        // ex : annee 2005, accident 12 -> 200500000012
        cle = (long long)annee * 100000000 + idAccident;

        // on ajoute l'accident dans l'AVL (rien si il y est deja), on le recupere, puis on y range le vehicule et la victime
        h = 0;
        racine = insererAVL(racine, cle, &h);
        accident = rechercherAVL(racine, cle);
        vehicule = trouverVehicule(accident, idVehicule, trajet, type);
        ajouterVictime(vehicule, age, genre, gravite, type);
    }

    int anneeCherchee = -1;
    int idCherche;

    // menu : on demande l'annee puis le numero, on cherche l'accident et on l'affiche, 0 pour quitter
    while (anneeCherchee != 0) {
        effacerEcran();
        // titre du menu en gras : \033[1m active le gras, \033[0m remet le texte normal
        printf("\033[1m");                                          
        printf("╔══════════════════════════════╗\n");               
        printf("║          CRASH_DATA          ║\n");               
        printf("║     Detail d'un accident     ║\n");               
        printf("╚══════════════════════════════╝\n\n");             
        printf("\033[0m");                                          
                                                                    
        printf("  Annee de l'accident (0 pour quitter) : ");        
        anneeCherchee = lireEntier();

        if (anneeCherchee != 0) {
            printf("  Numero de l'accident : ");                    
            idCherche = lireEntier();

            cle = (long long)anneeCherchee * 100000000 + idCherche;
            accident = rechercherAVL(racine, cle);

            if (accident == NULL) {
                // \033[31m ecrit le message en rouge, \033[0m remet la couleur normale
                printf("\n\033[31m  Aucun accident ne correspond a cette recherche\033[0m\n");   
            } else {
                printf("\n  Accident %d / %d\n", anneeCherchee, idCherche);
                printf("  ------------------------\n");
                afficherAccident(accident);
            }
            attendreEntree();
        }
    }

    // on libere tout l'arbre avant de quitter
    libererAVL(racine);
}
