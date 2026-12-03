typedef struct Age {
    int age;
    int compteur[3][2];
    struct Age *suivant;
} Age;

Age *creerAge(int age);
Age *insererVictime(Age *tete, int age, int type, int genre);
void libererListe(Age *tete);
void traitementAges(FILE *fichier);
