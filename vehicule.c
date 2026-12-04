#include "vehicule.h"

// création d'un véhicule
Vehicule* creerVehicule(int id, int trajet) {
    Vehicule* v = malloc(sizeof(Vehicule));
    if (v == NULL) {
        erreurFatale("mémoire insuffisante (création d'un véhicule).");
    }
    v->id = (unsigned short)id;
    v->trajet = (signed char)trajet;
    v->victimes = NULL;
    v->suivant = NULL;
    return v;
}

// cherche un véhicule avec son id 
Vehicule* rechercherVehicule(Vehicule* liste, int id) {
    while (liste != NULL) {
        if (liste->id == id) {
            return liste;
        }
        liste = liste->suivant;
    }
    return NULL;
}

// insertion triée par id
Vehicule* insererVehicule(Vehicule* liste, Vehicule* nouveau) {
    Vehicule* p;

    if (liste == NULL || nouveau->id < liste->id) {
        nouveau->suivant = liste;
        return nouveau;
    }

    p = liste;
    while (p->suivant != NULL && p->suivant->id < nouveau->id) {
        p = p->suivant;
    }
    nouveau->suivant = p->suivant;
    p->suivant = nouveau;
    return liste;
}

int compterVehicules(Vehicule* liste) {
    int nombre = 0;
    while (liste != NULL) {
        nombre++;
        liste = liste->suivant;
    }
    return nombre;
}

// libère les véhicules et leurs victimes
void libererVehicules(Vehicule* liste) {
    Vehicule* tmp;
    while (liste != NULL) {
        tmp = liste;
        liste = liste->suivant;
        libererVictimes(tmp->victimes);
        free(tmp);
    }
}
