#include "crash_data.h"

// lecture du fichier et création de l'AVL des accidents
// pour chaque ligne : accident -> véhicule -> victime
Arbre* lireDonneesCrash(const char* nomFichier, unsigned long* nbAccidents) {
    FILE* fichier;
    Ligne ligne;
    long numLigne = 1;
    Arbre* avl = NULL;
    Arbre* accident = NULL;
    Vehicule* vehicule;
    long long cle;
    int h;

    *nbAccidents = 0;
    fichier = ouvrirCSV(nomFichier);

    while (lireLigne(fichier, &ligne, &numLigne)) {
        cle = construireCle(ligne.annee, ligne.idAccident);

        if (accident == NULL || accident->cle != cle) {
            accident = rechercheAVL(avl, cle);
            if (accident == NULL) {
                accident = creerArbre(cle);
                h = 0;
                avl = insertionAVL(avl, accident, &h);
                *nbAccidents = *nbAccidents + 1;
            }
        }

        vehicule = rechercherVehicule(accident->vehicules, ligne.idVehicule);
        if (vehicule == NULL) {
            vehicule = creerVehicule(ligne.idVehicule, ligne.trajet);
            accident->vehicules = insererVehicule(accident->vehicules, vehicule);
        } else if (vehicule->trajet <= 0 && ligne.trajet > 0) {
            vehicule->trajet = (signed char)ligne.trajet;
        }

        vehicule->victimes = ajouterVictime(vehicule->victimes,
                                            creerVictime(calculerAge(&ligne), ligne.place,
                                                         ligne.typeUsager, ligne.gravite,
                                                         ligne.genre));
    }
    fclose(fichier);
    return avl;
}
