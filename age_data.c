#include "age_data.h"

// lecture du fichier pour AGE_DATA : chaque personne est ajoutée dans la liste des âges
ChainonAge* lireDonneesAge(const char* nomFichier, unsigned long* ignorees) {
    FILE* fichier;
    Ligne ligne;
    long numLigne = 1;
    int age;
    ChainonAge* liste = NULL;

    *ignorees = 0;
    fichier = ouvrirCSV(nomFichier);

    while (lireLigne(fichier, &ligne, &numLigne)) {
        age = calculerAge(&ligne);
        if (age < 0) {
            *ignorees = *ignorees + 1;
        } else {
            liste = ajouterPersonne(liste, age, ligne.typeUsager, ligne.genre);
        }
    }
    fclose(fichier);
    return liste;
}
