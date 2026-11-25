#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "couleurs.h"
#include "year_data.h"
#include "age_data.h"
#include "crash_data.h"

#define BLOC "#"
#define LARGEUR 30

// outils d'affichage
void afficherUsage(const char* nomProgramme);
void afficherTitre(const char* titre);
void afficherBarre(int longueur, const char* couleur);
void afficherEspaces(int nombre);
void afficherAge(int age);
void viderBuffer(void);
int lireEntier(const char* invite, int min, int max);
const char* libelleGravite(int gravite);
const char* libelleGenre(int genre);
const char* libelleType(int typeUsager);
const char* libelleTrajet(int trajet);

// YEAR_DATA
void afficherLigneGravite(const char* libelle, unsigned int nombre,
                          unsigned int total, const char* couleur);
void afficherAnnee(const StatAnnee stats[], int annee);
void menuYearData(const char* nomFichier);

// AGE_DATA
int longueurBarre(unsigned int nombre, unsigned int maximum);
double pourcent(unsigned int nombre, unsigned int total);
void afficherLignesGenre(const ChainonAge* c, int type, int afficherH, int afficherF,
                         unsigned int total, unsigned int maximum);
void afficherPyramideGenre(const ChainonAge* liste, int type, int genre);
void afficherLignesType(const ChainonAge* c, const int afficherT[], int genre,
                        unsigned int total, unsigned int maximum);
void afficherRepartitionType(const ChainonAge* liste, int type, int genre);
int choisirType(void);
int choisirGenre(void);
void menuAgeData(const char* nomFichier);

// CRASH_DATA
void afficherVictimes(Victime* liste);
void afficherAccident(const Arbre* accident, int annee, int id);
void menuCrashData(const char* nomFichier);

#endif
