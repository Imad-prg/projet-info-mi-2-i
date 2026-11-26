#ifndef CSV_H
#define CSV_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "couleurs.h"

#define TAILLE_LIGNE 256

// une ligne du fichier (une ligne = une personne)
typedef struct {
    int annee;
    long idAccident;
    int idVehicule;
    int place;
    int typeUsager;
    int gravite;
    int genre;
    int anneeNaissance;
    int trajet;
} Ligne;

void erreurFatale(const char* message);
void erreurLigne(long numLigne, const char* message);
int codeValide(int code);
FILE* ouvrirCSV(const char* nomFichier);
int lireLigne(FILE* fichier, Ligne* ligne, long* numLigne);
int calculerAge(const Ligne* ligne);
char enMajuscule(char c);
int commencePar(const char* texte, const char* debut);
int estFichierCsv(const char* nomFichier);

#endif
