typedef struct Victime {
    short age;
    char genre;
    char gravite;
    char type;
    struct Victime *suivant;
} Victime;

typedef struct Vehicule {
    char id[8];
    char trajet;
    Victime *victimes;
    struct Vehicule *suivant;
} Vehicule;

typedef struct Accident {
    long long cle;
    Vehicule *vehicules;
    int equilibre;
    struct Accident *gauche;
    struct Accident *droite;
} Accident;

Accident *creerAccident(long long cle);
Accident *rotationGauche(Accident *a);
Accident *rotationDroite(Accident *a);
Accident *doubleRotationGauche(Accident *a);
Accident *doubleRotationDroite(Accident *a);
Accident *equilibrerAVL(Accident *a);
Accident *insererAVL(Accident *a, long long cle, int *h);
Accident *rechercherAVL(Accident *a, long long cle);
Vehicule *trouverVehicule(Accident *accident, char id[], int trajet, int type);
void ajouterVictime(Vehicule *vehicule, int age, int genre, int gravite, int type);
void afficherAccident(Accident *accident);
void libererAVL(Accident *a);
void traitementAccidents(FILE *fichier);
