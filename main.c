/* -----------------------------------------------
   main.c  -  Point d'entrée du programme
   Lancement : ./crashTech <TRAITEMENT> <fichier.csv>
   ----------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "affichage.h"

// argc = nombre d'arguments, argv = les arguments
// ex : ./crashTech YEAR_DATA data.csv  ->  argc = 3
int main(int argc, char* argv[]) {
    char* traitement;
    char* fichier;

    // ── VÉRIFICATION : il faut le traitement ET le fichier ───────────
    if (argc != 3) {
        afficherUsage(argv[0]);
        erreurFatale("nombre d'arguments incorrect (2 arguments attendus).");
    }

    traitement = argv[1];
    fichier = argv[2];

    // ── VÉRIFICATION : le fichier doit finir par .csv ────────────────
    if (estFichierCsv(fichier) == 0) {
        afficherUsage(argv[0]);
        erreurFatale("le fichier de données doit être un fichier .csv");
    }

    afficherTitre("CRASH TECH - Accidents de la route en France");

    // on regarde seulement le début du mot : YEAR, AGE ou CRASH
    // (majuscules ou minuscules, la suite n'est pas vérifiée)

    // ── OPTION 1 : STATISTIQUES PAR ANNÉE (tableau) ──────────────────
    if (commencePar(traitement, "YEAR") == 1) {
        menuYearData(fichier);
    }

    // ── OPTION 2 : PYRAMIDE DES ÂGES (liste chaînée) ─────────────────
    else if (commencePar(traitement, "AGE") == 1) {
        menuAgeData(fichier);
    }

    // ── OPTION 3 : RECHERCHE D'UN ACCIDENT (AVL) ─────────────────────
    else if (commencePar(traitement, "CRASH") == 1) {
        menuCrashData(fichier);
    }

    // ── TRAITEMENT INCONNU ───────────────────────────────────────────
    else {
        afficherUsage(argv[0]);
        erreurFatale("traitement inconnu (il doit commencer par YEAR, AGE ou CRASH).");
    }

    return 0;
}
