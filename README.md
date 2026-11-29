# CY Crash Tech - Projet en C

Ce projet est un programme écrit en langage C qui permet d'observer des statistiques sur les accidents de la route survenus en France entre 2005 et 2024, à partir d'un fichier de données `.csv` (statistiques par année, pyramide des âges et recherche d'un accident).

## Compilation

Assurez-vous d'avoir le compilateur `gcc` et l'outil `make` installés.

Ouvrez un terminal.

Placez-vous dans le dossier du projet.

Tapez la commande suivante pour compiler :

```bash
make
```

Cela générera un exécutable nommé `crashTech`.

## Exécution

Pour lancer le programme, tapez la commande suivante en indiquant le traitement voulu et le fichier de données :

```bash
./crashTech YEAR_DATA data.csv
```

```bash
./crashTech AGE_DATA data.csv
```

```bash
./crashTech CRASH_DATA data.csv
```

- `YEAR_DATA` : affiche, pour l'année choisie, le nombre d'accidents et le nombre de tués, de blessés graves, de blessés légers et d'indemnes.
- `AGE_DATA` : affiche une pyramide des âges, par genre ou par type de personne (conducteur, passager, piéton), avec des filtres.
- `CRASH_DATA` : recherche un accident par son année et son identifiant et affiche ses véhicules et ses victimes.

Le programme reconnaît le traitement par son début : il doit commencer par `YEAR`, `AGE` ou `CRASH`, en majuscules ou en minuscules (`YEAR_DATA`, `year`, `Age_Data`...). Le fichier peut avoir n'importe quel nom, mais il doit finir par `.csv`.

Dans chaque menu, tapez `0` pour quitter.

## Nettoyage

Pour supprimer les fichiers objets et l'exécutable générés :

```bash
make clean
```
