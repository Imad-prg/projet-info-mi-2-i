#ifndef AVL_H
#define AVL_H

#include <stdlib.h>
#include "vehicule.h"

// un noeud = un accident
typedef struct Arbre {
    long long cle;
    Vehicule* vehicules;
    struct Arbre* fg;
    struct Arbre* fd;
    signed char equilibre;   // hauteur droite - hauteur gauche
} Arbre;

long long construireCle(int annee, long idAccident);
Arbre* creerArbre(long long cle);
Arbre* rechercheAVL(Arbre* a, long long cle);
Arbre* rotationGauche(Arbre* a);
Arbre* rotationDroite(Arbre* a);
Arbre* doubleRotationGauche(Arbre* a);
Arbre* doubleRotationDroite(Arbre* a);
Arbre* equilibrerAVL(Arbre* a);
Arbre* insertionAVL(Arbre* a, Arbre* nouveau, int* h);
void libererAVL(Arbre* a);

#endif
