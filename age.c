#include "age.h"

ChainonAge* creerChainonAge(int age) {
    int t, g;
    ChainonAge* c = malloc(sizeof(ChainonAge));
    if (c == NULL) {
        erreurFatale("mémoire insuffisante (création d'un chaînon âge).");
    }
    c->age = (unsigned char)age;
    for (t = 0; t < NB_TYPES; t++) {
        for (g = 0; g < NB_GENRES; g++) {
            c->compteurs[t][g] = 0;
        }
    }
    c->suivant = NULL;
    return c;
}

// ajoute une personne dans la liste des âges (la liste reste triée)
ChainonAge* ajouterPersonne(ChainonAge* liste, int age, int type, int genre) {
    ChainonAge* p;
    ChainonAge* cible;
    ChainonAge* nouveau;

    if (type < 1 || type > 3) {
        type = 0;
    }
    if (genre < 1 || genre > 2) {
        genre = 0;
    }

    if (liste == NULL || age < liste->age) {
        nouveau = creerChainonAge(age);
        nouveau->suivant = liste;
        liste = nouveau;
        cible = nouveau;
    } else {
        p = liste;
        while (p->suivant != NULL && p->suivant->age <= age) {
            p = p->suivant;
        }
        if (p->age == age) {
            cible = p;
        } else {
            nouveau = creerChainonAge(age);
            nouveau->suivant = p->suivant;
            p->suivant = nouveau;
            cible = nouveau;
        }
    }

    cible->compteurs[type][genre]++;
    return liste;
}

// nombre de personnes d'un âge selon le type et le genre (TOUS = pas de filtre)
unsigned int compter(const ChainonAge* c, int type, int genre) {
    unsigned int total = 0;
    int t, g;
    for (t = 0; t < NB_TYPES; t++) {
        for (g = 0; g < NB_GENRES; g++) {
            if ((type == TOUS || type == t) && (genre == TOUS || genre == g)) {
                total += c->compteurs[t][g];
            }
        }
    }
    return total;
}

void libererListeAges(ChainonAge* liste) {
    ChainonAge* tmp;
    while (liste != NULL) {
        tmp = liste;
        liste = liste->suivant;
        free(tmp);
    }
}
