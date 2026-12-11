# Crash Tech

Programme en C qui affiche des statistiques sur les accidents de la route en France entre 2005 et 2024.

## Compiler

```
make
```

## Exécuter

```
./crashTech <MODE> <fichier.csv>
```

Exemple :

```
./crashTech YEAR_DATA cy_crash_tech_small_sorted.csv
```

On peut aussi utiliser :

```
make run ARGS="YEAR_DATA cy_crash_tech_small_sorted.csv"
```

## Les modes

- **YEAR_DATA** : statistiques par année. Taper une année (entre 2005 et 2024) pour voir le nombre d'accidents, d'indemnes, de tués, de blessés graves et de blessés légers. Taper 0 pour quitter.
- **AGE_DATA** : pyramide des âges des victimes. Choisir l'affichage (1 par genre, 2 par type), puis les filtres (0 pour tous). Taper 0 pour quitter.
- **CRASH_DATA** : détail d'un accident. Taper l'année puis le numéro de l'accident pour voir ses véhicules et ses victimes. Taper 0 pour quitter.

## Nettoyer

```
make clean
```

## Auteurs

- Najm-Eddine ASABBAN
- Sami Zaarour
