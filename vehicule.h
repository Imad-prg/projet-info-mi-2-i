#ifndef VEHICULE_H
#define VEHICULE_H

#include <stdlib.h>
#include "victime.h"

// liste des véhicules d'un accident
typedef struct Vehicule {
    Victime* victimes;
    struct Vehicule* suivant;
    unsigned short id;
    signed char trajet;
} Vehicule;

Vehicule* creerVehicule(int id, int trajet);
Vehicule* rechercherVehicule(Vehicule* liste, int id);
Vehicule* insererVehicule(Vehicule* liste, Vehicule* nouveau);
int compterVehicules(Vehicule* liste);
void libererVehicules(Vehicule* liste);

#endif
