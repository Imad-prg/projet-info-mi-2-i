#ifndef AGE_H
#define AGE_H

#include <stdlib.h>
#include "csv.h"

#define NB_TYPES 4    
#define NB_GENRES 3   
#define TOUS -1       

// liste chaînée des âges 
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
