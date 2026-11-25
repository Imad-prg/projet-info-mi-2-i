#ifndef YEAR_DATA_H
#define YEAR_DATA_H

#include <stdio.h>
#include "csv.h"
#include "avl.h"

#define ANNEE_MIN 2005
#define ANNEE_MAX 2024
#define NB_ANNEES (ANNEE_MAX - ANNEE_MIN + 1)
#define NB_GRAVITES 5

// stats d'une année (une case du tableau)
typedef struct {
    unsigned int nbAccidents;
    unsigned int nbVictimes;
    unsigned int gravites[NB_GRAVITES];
} StatAnnee;

void initialiserStats(StatAnnee stats[]);
unsigned long lireDonneesAnnee(const char* nomFichier, StatAnnee stats[]);

#endif
