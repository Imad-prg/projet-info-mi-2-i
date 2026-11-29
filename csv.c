#include "csv.h"

#define AGE_MAX 120

// affiche l'erreur en rouge et quitte le programme
void erreurFatale(const char* message) {
    printf(ROUGE GRAS "ERREUR : " RESET ROUGE "%s" RESET "\n", message);
    exit(EXIT_FAILURE);
}

// erreur avec le numéro de la ligne
void erreurLigne(long numLigne, const char* message) {
    printf(ROUGE GRAS "ERREUR : " RESET ROUGE "ligne %ld du fichier : %s" RESET "\n",
            numLigne, message);
    exit(EXIT_FAILURE);
}

// renvoie 1 si la valeur est correcte , 0 sinon
int codeValide(int code) {
    if (code >= -1 && code <= 127) {
        return 1;
    }
    return 0;
}

// ouverture du fichier + vérif de l'en-tête
FILE* ouvrirCSV(const char* nomFichier) {
    FILE* fichier;
    char entete[TAILLE_LIGNE];

    fichier = fopen(nomFichier, "r");
    if (fichier == NULL) {
        printf(ROUGE GRAS "ERREUR : " RESET ROUGE
                "impossible d'ouvrir le fichier \"%s\" (fichier absent ou illisible)." RESET "\n",
                nomFichier);
        exit(EXIT_FAILURE);
    }

    if (fgets(entete, TAILLE_LIGNE, fichier) == NULL) {
        erreurFatale("le fichier de données est vide.");
    }
    if (strncmp(entete, "year;", 5) != 0) {
        erreurFatale("la première ligne du fichier n'est pas l'en-tête attendu (year;collision_id;...).");
    }
    return fichier;
}

// lit une ligne et la range dans la structure Ligne
// renvoie 0 quand on arrive à la fin du fichier
int lireLigne(FILE* fichier, Ligne* ligne, long* numLigne) {
    char texteLigne[TAILLE_LIGNE];   
    int nbValeursLues;               

    while (fgets(texteLigne, TAILLE_LIGNE, fichier) != NULL) {
        *numLigne = *numLigne + 1;

        // ligne vide  
        if (texteLigne[0] == '\n' || texteLigne[0] == '\r' || texteLigne[0] == '\0') {
            continue;
        }

        // on découpe le texte en 9 nombres séparés 
        nbValeursLues = sscanf(texteLigne, "%d;%ld;%d;%d;%d;%d;%d;%d;%d",
                               &ligne->annee, &ligne->idAccident, &ligne->idVehicule,
                               &ligne->place, &ligne->typeUsager, &ligne->gravite,
                               &ligne->genre, &ligne->anneeNaissance, &ligne->trajet);
        if (nbValeursLues != 9) {
            erreurLigne(*numLigne, "format invalide (9 nombres séparés par des ';' attendus).");
        }

        if (ligne->annee < 1900 || ligne->annee > 2100) {
            erreurLigne(*numLigne, "année de l'accident invalide.");
        }
        if (ligne->idAccident < 0 || ligne->idAccident > 99999999) {
            erreurLigne(*numLigne, "identifiant d'accident invalide (8 chiffres maximum).");
        }
        if (ligne->idVehicule < 0 || ligne->idVehicule > 65535) {
            erreurLigne(*numLigne, "identifiant de véhicule invalide.");
        }
        if (codeValide(ligne->place) == 0 || codeValide(ligne->typeUsager) == 0
            || codeValide(ligne->gravite) == 0 || codeValide(ligne->genre) == 0
            || codeValide(ligne->trajet) == 0) {
            erreurLigne(*numLigne, "une des valeurs (place, type, gravité, genre, trajet) est hors limites.");
        }
        return 1;
    }

    if (ferror(fichier)) {
        erreurFatale("erreur pendant la lecture du fichier.");
    }
    return 0;
}


int calculerAge(const Ligne* ligne) {
    int age = ligne->annee - ligne->anneeNaissance;
    if (age < 0 || age > AGE_MAX) {
        return -1;
    }
    return age;
}


char enMajuscule(char c) {
    if (c >= 'a' && c <= 'z') {
        return c - 'a' + 'A';
    }
    return c;
}

// renvoie 1 si texte commence par debut , 0 sinon
int commencePar(const char* texte, const char* debut) {
    int i = 0;
    while (debut[i] != '\0') {
        // texte trop court, ou une lettre différente
        if (texte[i] == '\0' || enMajuscule(texte[i]) != enMajuscule(debut[i])) {
            return 0;
        }
        i++;
    }
    return 1;
}

// renvoie 1 si le nom du fichier finit par .csv , 0 sinon
int estFichierCsv(const char* nomFichier) {
    int longueur = strlen(nomFichier);

    // il faut au moins un caractère avant ".csv"
    if (longueur < 5) {
        return 0;
    }
    if (nomFichier[longueur - 4] == '.'
        && enMajuscule(nomFichier[longueur - 3]) == 'C'
        && enMajuscule(nomFichier[longueur - 2]) == 'S'
        && enMajuscule(nomFichier[longueur - 1]) == 'V') {
        return 1;
    }
    return 0;
}
