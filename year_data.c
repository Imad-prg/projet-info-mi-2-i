#include "year_data.h"

void initialiserStats(StatAnnee stats[]) {
    int i, j;
    for (i = 0; i < NB_ANNEES; i++) {
        stats[i].nbAccidents = 0;
        stats[i].nbVictimes = 0;
        for (j = 0; j < NB_GRAVITES; j++) {
            stats[i].gravites[j] = 0;
        }
    }
}

// lecture du fichier pour YEAR_DATA
// on utilise un AVL pour compter chaque accident une seule fois
unsigned long lireDonneesAnnee(const char* nomFichier, StatAnnee stats[]) {
    FILE* fichier;
    Ligne ligne;
    long numLigne = 1;
    unsigned long ignorees = 0;
    Arbre* dejaVus = NULL;
    long long cle;
    long long derniereCle = -1;
    int h;
    int gravite;
    StatAnnee* s;

    fichier = ouvrirCSV(nomFichier);

    while (lireLigne(fichier, &ligne, &numLigne)) {
        if (ligne.annee < ANNEE_MIN || ligne.annee > ANNEE_MAX) {
            ignorees++;
            continue;
        }
        s = &stats[ligne.annee - ANNEE_MIN];

        s->nbVictimes++;
        gravite = ligne.gravite;
        if (gravite < 1 || gravite > 4) {
            gravite = 0;
        }
        s->gravites[gravite]++;

        cle = construireCle(ligne.annee, ligne.idAccident);
        if (cle != derniereCle && rechercheAVL(dejaVus, cle) == NULL) {
            h = 0;
            dejaVus = insertionAVL(dejaVus, creerArbre(cle), &h);
            s->nbAccidents++;
        }
        derniereCle = cle;
    }
    fclose(fichier);
    libererAVL(dejaVus);

    return ignorees;
}
