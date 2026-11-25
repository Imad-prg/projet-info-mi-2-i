#ifndef AGE_H
#define AGE_H

#include <stdlib.h>
#include "csv.h"

#define NB_TYPES 4    // 0 inconnu, 1 conducteur, 2 passager, 3 piéton
#define NB_GENRES 3   // 0 non relevé, 1 homme, 2 femme
#define TOUS -1       // pas de filtre

// liste chaînée des âges : un chaînon = un âge
// compteurs[type][genre] = nombre de personnes de cet âge
typedef struct ChainonAge {
    struct ChainonAge* suivant;
    unsigned int compteurs[NB_TYPES][NB_GENRES];
    unsigned char age;
} ChainonAge;

ChainonAge* creerChainonAge(int age);
ChainonAge* ajouterPersonne(ChainonAge* liste, int age, int type, int genre);
unsigned int compter(const ChainonAge* c, int type, int genre);
void libererListeAges(ChainonAge* liste);

#endif
