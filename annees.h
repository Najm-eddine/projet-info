// les compteurs d'une annee (le tableau en contient 20, de 2005 a 2024)
typedef struct {
    int nbAccidents;
    int nbIndemnes;
    int nbTues;
    int nbBlessesGraves;
    int nbBlessesLegers;
} StatAnnee;

void traitementAnnees(FILE *fichier);
