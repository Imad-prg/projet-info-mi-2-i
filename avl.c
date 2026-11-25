#include "avl.h"

// clé = année + id de l'accident (ex : 200500000001)
long long construireCle(int annee, long idAccident) {
    return (long long)annee * 100000000 + idAccident;
}

Arbre* creerArbre(long long cle) {
    Arbre* noeud = malloc(sizeof(Arbre));
    if (noeud == NULL) {
        erreurFatale("mémoire insuffisante (création d'un noeud de l'AVL).");
    }
    noeud->cle = cle;
    noeud->vehicules = NULL;
    noeud->fg = NULL;
    noeud->fd = NULL;
    noeud->equilibre = 0;
    return noeud;
}

// recherche d'un accident dans l'AVL (comme dans un ABR)
Arbre* rechercheAVL(Arbre* a, long long cle) {
    if (a == NULL) {
        return NULL;
    } else if (a->cle == cle) {
        return a;
    } else if (cle < a->cle) {
        return rechercheAVL(a->fg, cle);
    } else {
        return rechercheAVL(a->fd, cle);
    }
}

// rotation gauche (cours AVL)
Arbre* rotationGauche(Arbre* a) {
    Arbre* pivot;
    int equilibreA, equilibrePivot, nouveau;

    pivot = a->fd;
    a->fd = pivot->fg;
    pivot->fg = a;

    equilibreA = a->equilibre;
    equilibrePivot = pivot->equilibre;

    // nouvel équilibre de a
    if (equilibrePivot > 0) {
        a->equilibre = equilibreA - equilibrePivot - 1;
    } else {
        a->equilibre = equilibreA - 1;
    }

    // équilibre du pivot = le plus petit des 3
    nouveau = equilibreA - 2;
    if (equilibreA + equilibrePivot - 2 < nouveau) {
        nouveau = equilibreA + equilibrePivot - 2;
    }
    if (equilibrePivot - 1 < nouveau) {
        nouveau = equilibrePivot - 1;
    }
    pivot->equilibre = nouveau;

    return pivot;
}

// rotation droite (cours AVL)
Arbre* rotationDroite(Arbre* a) {
    Arbre* pivot;
    int equilibreA, equilibrePivot, nouveau;

    pivot = a->fg;
    a->fg = pivot->fd;
    pivot->fd = a;

    equilibreA = a->equilibre;
    equilibrePivot = pivot->equilibre;

    // nouvel équilibre de a
    if (equilibrePivot < 0) {
        a->equilibre = equilibreA - equilibrePivot + 1;
    } else {
        a->equilibre = equilibreA + 1;
    }

    // équilibre du pivot = le plus grand des 3
    nouveau = equilibreA + 2;
    if (equilibreA + equilibrePivot + 2 > nouveau) {
        nouveau = equilibreA + equilibrePivot + 2;
    }
    if (equilibrePivot + 1 > nouveau) {
        nouveau = equilibrePivot + 1;
    }
    pivot->equilibre = nouveau;

    return pivot;
}

// double rotation gauche
Arbre* doubleRotationGauche(Arbre* a) {
    a->fd = rotationDroite(a->fd);
    return rotationGauche(a);
}

// double rotation droite
Arbre* doubleRotationDroite(Arbre* a) {
    a->fg = rotationGauche(a->fg);
    return rotationDroite(a);
}

// on rééquilibre si l'équilibre vaut 2 ou -2
Arbre* equilibrerAVL(Arbre* a) {
    if (a->equilibre >= 2) {
        if (a->fd->equilibre >= 0) {
            return rotationGauche(a);
        } else {
            return doubleRotationGauche(a);
        }
    } else if (a->equilibre <= -2) {
        if (a->fg->equilibre <= 0) {
            return rotationDroite(a);
        } else {
            return doubleRotationDroite(a);
        }
    }
    return a;
}

// insertion dans l'AVL, h sert à savoir si la hauteur a changé
Arbre* insertionAVL(Arbre* a, Arbre* nouveau, int* h) {
    if (a == NULL) {
        *h = 1;
        return nouveau;
    } else if (nouveau->cle < a->cle) {
        a->fg = insertionAVL(a->fg, nouveau, h);
        // insertion à gauche : l'équilibre doit baisser
        if (*h == 1) {
            *h = -1;
        }
    } else if (nouveau->cle > a->cle) {
        a->fd = insertionAVL(a->fd, nouveau, h);
    } else {
        *h = 0;
        return a;
    }

    if (*h != 0) {
        a->equilibre = a->equilibre + *h;
        a = equilibrerAVL(a);
        if (a->equilibre == 0) {
            *h = 0;
        } else {
            *h = 1;
        }
    }
    return a;
}

// libère tout l'arbre
void libererAVL(Arbre* a) {
    if (a != NULL) {
        libererAVL(a->fg);
        libererAVL(a->fd);
        libererVehicules(a->vehicules);
        free(a);
    }
}
