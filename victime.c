#include "victime.h"

Victime* creerVictime(int age, int place, int typeUsager, int gravite, int genre) {
    Victime* v = malloc(sizeof(Victime));
    if (v == NULL) {
        erreurFatale("mémoire insuffisante (création d'une victime).");
    }
    v->age = (short)age;
    v->place = (signed char)place;
    v->typeUsager = (signed char)typeUsager;
    v->gravite = (signed char)gravite;
    v->genre = (signed char)genre;
    v->suivant = NULL;
    return v;
}

// ajout à la fin de la liste
Victime* ajouterVictime(Victime* liste, Victime* nouvelle) {
    Victime* p;
    if (liste == NULL) {
        return nouvelle;
    }
    p = liste;
    while (p->suivant != NULL) {
        p = p->suivant;
    }
    p->suivant = nouvelle;
    return liste;
}

int compterVictimes(Victime* liste) {
    int nombre = 0;
    while (liste != NULL) {
        nombre++;
        liste = liste->suivant;
    }
    return nombre;
}

void libererVictimes(Victime* liste) {
    Victime* tmp;
    while (liste != NULL) {
        tmp = liste;
        liste = liste->suivant;
        free(tmp);
    }
}
