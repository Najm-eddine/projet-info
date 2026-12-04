typedef struct Age {
    int age;
    int compteur[3][2];
    struct Age *suivant;
} Age;

Age *creerAge(int age);
Age *insererVictime(Age *tete, int age, int type, int genre);
int compterVictimes(Age *chainon, int filtreType, int filtreGenre);
void afficherPyramide(Age *tete, int choix, int filtreType, int filtreGenre);
void libererListe(Age *tete);
void traitementAges(FILE *fichier);
