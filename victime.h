#ifndef VICTIME_H
#define VICTIME_H

#include <stdlib.h>
#include "csv.h"

// liste des victimes d'un véhicule
typedef struct Victime {
    struct Victime* suivant;
    short age;
    signed char place;
    signed char typeUsager;
    signed char gravite;
    signed char genre;
} Victime;

Victime* creerVictime(int age, int place, int typeUsager, int gravite, int genre);
Victime* ajouterVictime(Victime* liste, Victime* nouvelle);
int compterVictimes(Victime* liste);
void libererVictimes(Victime* liste);

#endif
