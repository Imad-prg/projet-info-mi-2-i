#include "affichage.h"

// OUTILS D'AFFICHAGE 

void afficherUsage(const char* nomProgramme) {
    printf("Utilisation : %s <TRAITEMENT> <fichier.csv>\n", nomProgramme);
    printf("Traitements possibles :\n");
    printf("  YEAR_DATA   statistiques par année (2005 - 2024)\n");
    printf("  AGE_DATA    pyramide des âges des victimes\n");
    printf("  CRASH_DATA  recherche d'un accident (année + identifiant)\n");
}

void afficherTitre(const char* titre) {
    printf("\n" CYAN GRAS "==================================================\n");
    printf("  %s\n", titre);
    printf("==================================================" RESET "\n");
}

void afficherBarre(int longueur, const char* couleur) {
    int i;
    printf("%s", couleur);
    for (i = 0; i < longueur; i++) {
        printf(BLOC);
    }
    printf(RESET);
}

void afficherEspaces(int nombre) {
    int i;
    for (i = 0; i < nombre; i++) {
        printf(" ");
    }
}

// affiche l'âge sur 3 caractères pour que la pyramide reste alignée
void afficherAge(int age) {
    if (age < 10) {
        printf("  ");
    } else if (age < 100) {
        printf(" ");
    }
    printf("%d", age);
}

void viderBuffer() {
    int c;
    c = getchar();
    while (c != '\n' && c != EOF) {
        c = getchar();
    }
}

int lireEntier(const char* invite, int min, int max) {
    int valeur;
    int resultat;

    while (1) {
        printf("%s", invite);
        resultat = scanf("%d", &valeur);

        if (resultat == EOF) {
            printf("\n");
            return min;
        }
        viderBuffer();

        if (resultat == 1 && valeur >= min && valeur <= max) {
            return valeur;
        }
        printf(ROUGE "  Saisie invalide : entrez un entier entre %d et %d." RESET "\n", min, max);
    }
}

const char* libelleGravite(int gravite) {
    switch (gravite) {
        case 1:  return "indemne";
        case 2:  return "tué";
        case 3:  return "blessé grave";
        case 4:  return "blessé léger";
        default: return "gravité non renseignée";
    }
}

const char* libelleGenre(int genre) {
    switch (genre) {
        case 1:  return "homme";
        case 2:  return "femme";
        default: return "genre non relevé";
    }
}

const char* libelleType(int typeUsager) {
    switch (typeUsager) {
        case 1:  return "conducteur";
        case 2:  return "passager";
        case 3:  return "piéton";
        default: return "type inconnu";
    }
}

const char* libelleTrajet(int trajet) {
    switch (trajet) {
        case 1:  return "domicile - travail";
        case 2:  return "domicile - école";
        case 3:  return "courses";
        case 4:  return "déplacement professionnel";
        case 5:  return "loisirs";
        default:
            if (trajet >= 6) {
                return "autre";
            }
            return "non renseigné";
    }
}

// YEAR_DATA 

// affiche une ligne 
void afficherLigneGravite(const char* libelle, unsigned int nombre,
                          unsigned int total, const char* couleur) {
    double pourcentage = 0.0;

    if (total > 0) {
        pourcentage = 100.0 * nombre / total;
    }
    printf("%s  %s : %u  (%.2f %%)" RESET "\n", couleur, libelle, nombre, pourcentage);
}

// affiche les stats d'une année
void afficherAnnee(const StatAnnee stats[], int annee) {
    const StatAnnee* s = &stats[annee - ANNEE_MIN];
    char titre[64];

    sprintf(titre, "Statistiques de l'année %d", annee);
    afficherTitre(titre);

    if (s->nbVictimes == 0) {
        printf(JAUNE "  Aucune donnée pour cette année dans le fichier." RESET "\n");
        return;
    }

    printf(GRAS "  Nombre total d'accidents : %u" RESET "\n", s->nbAccidents);
    printf(GRAS "  Nombre de personnes impliquées : %u" RESET "\n\n", s->nbVictimes);
    printf("  Répartition des personnes selon la gravité :\n");
    afficherLigneGravite("Tués          ", s->gravites[2], s->nbVictimes, ROUGE);
    afficherLigneGravite("Blessés graves", s->gravites[3], s->nbVictimes, MAGENTA);
    afficherLigneGravite("Blessés légers", s->gravites[4], s->nbVictimes, JAUNE);
    afficherLigneGravite("Indemnes      ", s->gravites[1], s->nbVictimes, VERT);
    if (s->gravites[0] > 0) {
        afficherLigneGravite("Non renseigné ", s->gravites[0], s->nbVictimes, CYAN);
    }
}

// menu YEAR_DATA 
void menuYearData(const char* nomFichier) {
    StatAnnee stats[NB_ANNEES];
    unsigned long ignorees;
    int annee;
    char invite[80];

    printf("Lecture du fichier \"%s\" en cours...\n", nomFichier);
    initialiserStats(stats);
    ignorees = lireDonneesAnnee(nomFichier, stats);
    printf(VERT "Lecture terminée." RESET "\n");
    if (ignorees > 0) {
        printf(JAUNE "%lu ligne(s) ignorée(s) car l'année n'est pas entre %d et %d." RESET "\n",
               ignorees, ANNEE_MIN, ANNEE_MAX);
    }

    sprintf(invite, "\nAnnée à consulter (%d - %d), ou 0 pour quitter : ", ANNEE_MIN, ANNEE_MAX);

    do {
        afficherTitre("YEAR_DATA - Statistiques par année");
        annee = lireEntier(invite, 0, ANNEE_MAX);
        if (annee != 0) {
            if (annee < ANNEE_MIN) {
                printf(ROUGE "  Année invalide : choisissez entre %d et %d." RESET "\n",
                       ANNEE_MIN, ANNEE_MAX);
            } else {
                afficherAnnee(stats, annee);
            }
        }
    } while (annee != 0);

    printf("Au revoir !\n");
}

//  AGE_DATA 

int longueurBarre(unsigned int nombre, unsigned int maximum) {
    int longueur;
    if (nombre == 0 || maximum == 0) {
        return 0;
    }
    longueur = (int)((double)nombre * LARGEUR / maximum + 0.5);
    if (longueur == 0) {
        longueur = 1;
    }
    return longueur;
}

double pourcent(unsigned int nombre, unsigned int total) {
    if (total == 0) {
        return 0.0;
    }
    return 100.0 * nombre / total;
}

// affiche un pourcentage sur 6 caractères (ex : " 2.14%") pour que les colonnes restent alignées
void afficherPourcent(double pourcentage) {
    if (pourcentage < 10) {
        printf(" ");
    }
    printf("%.2f%%", pourcentage);
}

// affiche une ligne de la pyramide
void afficherLignesGenre(const ChainonAge* c, int type, int afficherH, int afficherF,
                         unsigned int total, unsigned int maximum) {
    unsigned int h, f;
    int lh, lf;

    if (c == NULL) {
        return;
    }
    afficherLignesGenre(c->suivant, type, afficherH, afficherF, total, maximum);

    h = 0;
    f = 0;
    if (afficherH == 1) {
        h = compter(c, type, 1);
    }
    if (afficherF == 1) {
        f = compter(c, type, 2);
    }
    if (h == 0 && f == 0) {
        return;
    }
    lh = longueurBarre(h, maximum);
    lf = longueurBarre(f, maximum);

    if (afficherH == 1 && afficherF == 1) {
        // les deux genres : vraie pyramide, hommes à gauche et femmes à droite
        printf("  ");
        afficherEspaces(LARGEUR - lh);
        afficherBarre(lh, BLEU);
        printf(" ");
        afficherAge(c->age);
        printf(" ");
        afficherBarre(lf, MAGENTA);
        afficherEspaces(LARGEUR - lf);
    } else if (afficherH == 1) {
        // seulement les hommes : une seule barre après l'âge
        printf("  ");
        afficherAge(c->age);
        printf(" | ");
        afficherBarre(lh, BLEU);
        afficherEspaces(LARGEUR - lh);
    } else {
        // seulement les femmes : une seule barre après l'âge
        printf("  ");
        afficherAge(c->age);
        printf(" | ");
        afficherBarre(lf, MAGENTA);
        afficherEspaces(LARGEUR - lf);
    }
    // on affiche seulement le pourcentage des genres choisis
    if (afficherH == 1) {
        printf("  " BLEU "H ");
        afficherPourcent(pourcent(h, total));
        printf(RESET);
    }
    if (afficherF == 1) {
        printf("  " MAGENTA "F ");
        afficherPourcent(pourcent(f, total));
        printf(RESET);
    }
    printf("\n");
}

// pyramide des âges par genre
void afficherPyramideGenre(const ChainonAge* liste, int type, int genre) {
    const ChainonAge* c;
    unsigned int total = 0, maximum = 0, h, f;
    int afficherH = 0;
    int afficherF = 0;

    if (genre == TOUS || genre == 1) {
        afficherH = 1;
    }
    if (genre == TOUS || genre == 2) {
        afficherF = 1;
    }

    // total et maximum ( maximum sert pour la taille des barres)
    for (c = liste; c != NULL; c = c->suivant) {
        h = 0;
        f = 0;
        if (afficherH == 1) {
            h = compter(c, type, 1);
        }
        if (afficherF == 1) {
            f = compter(c, type, 2);
        }
        total = total + h + f;
        if (h > maximum) {
            maximum = h;
        }
        if (f > maximum) {
            maximum = f;
        }
    }

    afficherTitre("Pyramide des âges par genre");
    if (type == TOUS) {
        printf("  Personnes : tous types");
    } else {
        printf("  Personnes : %s", libelleType(type));
    }
    printf("  |  Total affiché : %u\n", total);
    if (total == 0) {
        printf(JAUNE "  Aucune personne ne correspond à ces critères." RESET "\n");
        return;
    }
    printf("  Pourcentages calculés sur le total affiché.\n\n");
    if (afficherH == 1 && afficherF == 1) {
        // les deux genres : titres de chaque côté, et "ÂGE" sous la colonne du milieu
        printf("  " BLEU "HOMMES" RESET);
        afficherEspaces(LARGEUR - 1);
        printf(MAGENTA "FEMMES" RESET "\n");
        afficherLignesGenre(liste, type, afficherH, afficherF, total, maximum);
        afficherEspaces(LARGEUR + 3);
        printf("ÂGE\n");
    } else {
        // un seul genre : une seule colonne
        if (afficherH == 1) {
            printf("  ÂGE | " BLEU "HOMMES" RESET "\n");
        } else {
            printf("  ÂGE | " MAGENTA "FEMMES" RESET "\n");
        }
        afficherLignesGenre(liste, type, afficherH, afficherF, total, maximum);
    }
}

// affiche une ligne par âge avec les 3 types de personnes 
void afficherLignesType(const ChainonAge* c, const int afficherT[], int genre,
                        unsigned int total, unsigned int maximum) {
    const char* couleurs[NB_TYPES] = {RESET, CYAN, JAUNE, VERT};
    unsigned int nombres[NB_TYPES];
    unsigned int somme = 0;
    int t, longueurTotale = 0, longueur;

    if (c == NULL) {
        return;
    }
    afficherLignesType(c->suivant, afficherT, genre, total, maximum);

    for (t = 1; t < NB_TYPES; t++) {
        nombres[t] = 0;
        if (afficherT[t] == 1) {
            nombres[t] = compter(c, t, genre);
        }
        somme = somme + nombres[t];
    }
    if (somme == 0) {
        return;
    }

    printf("  ");
    afficherAge(c->age);
    printf(" | ");
    for (t = 1; t < NB_TYPES; t++) {
        longueur = (int)((double)nombres[t] * LARGEUR_TYPE / maximum + 0.5);
        if (longueur == 0 && nombres[t] > 0) {
            longueur = 1;
        }
        afficherBarre(longueur, couleurs[t]);
        longueurTotale = longueurTotale + longueur;
    }
    // espaces pour que les pourcentages commencent tous à la même colonne
    afficherEspaces(LARGEUR_TYPE + 3 - longueurTotale);
    for (t = 1; t < NB_TYPES; t++) {
        if (afficherT[t] == 1) {
            printf("%s", couleurs[t]);
            afficherPourcent(pourcent(nombres[t], total));
            printf(RESET "  ");
        }
    }
    printf("\n");
}

// répartition des âges par type de personne
void afficherRepartitionType(const ChainonAge* liste, int type, int genre) {
    const ChainonAge* c;
    int afficherT[NB_TYPES];
    unsigned int total = 0, maximum = 0, somme;
    int t;

    // quels types on affiche 
    afficherT[0] = 0;
    for (t = 1; t < NB_TYPES; t++) {
        if (type == TOUS || type == t) {
            afficherT[t] = 1;
        } else {
            afficherT[t] = 0;
        }
    }

    // total et maximum 
    for (c = liste; c != NULL; c = c->suivant) {
        somme = 0;
        for (t = 1; t < NB_TYPES; t++) {
            if (afficherT[t] == 1) {
                somme = somme + compter(c, t, genre);
            }
        }
        total = total + somme;
        if (somme > maximum) {
            maximum = somme;
        }
    }

    afficherTitre("Répartition des âges par type de personne");
    if (genre == TOUS) {
        printf("  Genre : tous");
    } else {
        printf("  Genre : %s", libelleGenre(genre));
    }
    printf("  |  Total affiché : %u\n", total);
    if (total == 0) {
        printf(JAUNE "  Aucune personne ne correspond à ces critères." RESET "\n");
        return;
    }
    printf("  Légende : ");
    if (afficherT[1] == 1) {
        printf(CYAN BLOC " conducteurs  " RESET);
    }
    if (afficherT[2] == 1) {
        printf(JAUNE BLOC " passagers  " RESET);
    }
    if (afficherT[3] == 1) {
        printf(VERT BLOC " piétons" RESET);
    }
    printf("\n  Pourcentages calculés sur le total affiché.\n\n");
    // titres des colonnes, au-dessus des pourcentages
    printf("  ÂGE | ");
    afficherEspaces(LARGEUR_TYPE + 3);
    if (afficherT[1] == 1) {
        printf(CYAN " cond." RESET "  ");
    }
    if (afficherT[2] == 1) {
        printf(JAUNE " pass." RESET "  ");
    }
    if (afficherT[3] == 1) {
        printf(VERT " piét." RESET "  ");
    }
    printf("\n");

    afficherLignesType(liste, afficherT, genre, total, maximum);
}

// sous-menu :  type de personne
int choisirType() {
    int choix;
    printf("\n  Type de personne :\n");
    printf("    0. Tous\n    1. Conducteurs\n    2. Passagers\n    3. Piétons\n");
    choix = lireEntier("  Votre choix : ", 0, 3);
    if (choix == 0) {
        return TOUS;
    }
    return choix;
}

// sous-menu : le genre
int choisirGenre() {
    int choix;
    printf("\n  Genre :\n");
    printf("    0. Tous\n    1. Hommes\n    2. Femmes\n");
    choix = lireEntier("  Votre choix : ", 0, 2);
    if (choix == 0) {
        return TOUS;
    }
    return choix;
}

// menu AGE_DATA 
void menuAgeData(const char* nomFichier) {
    ChainonAge* liste;
    unsigned long ignorees;
    int choix, type, genre;

    printf("Lecture du fichier \"%s\" en cours...\n", nomFichier);
    liste = lireDonneesAge(nomFichier, &ignorees);
    printf(VERT "Lecture terminée." RESET "\n");
    if (ignorees > 0) {
        printf(JAUNE "%lu personne(s) ignorée(s) (âge incohérent)." RESET "\n", ignorees);
    }

    do {
        afficherTitre("AGE_DATA - Statistiques par âge");
        printf("  1. Pyramide des âges par genre (hommes / femmes)\n");
        printf("  2. Répartition des âges par type de personne\n");
        printf("  0. Quitter\n");
        choix = lireEntier("  Votre choix : ", 0, 2);

        if (choix != 0) {
            type = choisirType();
            genre = choisirGenre();
            if (choix == 1) {
                afficherPyramideGenre(liste, type, genre);
            } else {
                afficherRepartitionType(liste, type, genre);
            }
        }
    } while (choix != 0);

    libererListeAges(liste);
    printf("Au revoir !\n");
}

//  CRASH_DATA 

// affiche les victimes d'un véhicule
void afficherVictimes(Victime* liste) {
    const char* couleur;
    while (liste != NULL) {
        if (liste->gravite == 2) {
            couleur = ROUGE;
        } else if (liste->gravite == 3) {
            couleur = MAGENTA;
        } else if (liste->gravite == 4) {
            couleur = JAUNE;
        } else {
            couleur = VERT;
        }

        printf("      - %s, %s, ", libelleType(liste->typeUsager), libelleGenre(liste->genre));
        if (liste->age >= 0) {
            printf("%d ans", liste->age);
        } else {
            printf("âge inconnu");
        }
        printf(", %s%s" RESET "\n", couleur, libelleGravite(liste->gravite));
        liste = liste->suivant;
    }
}

// affiche toutes les infos d'un accident
void afficherAccident(const Arbre* accident, int annee, int id) {
    Vehicule* v;
    int nbVictimes = 0;
    char titre[80];

    for (v = accident->vehicules; v != NULL; v = v->suivant) {
        nbVictimes = nbVictimes + compterVictimes(v->victimes);
    }

    sprintf(titre, "Accident %d de l'année %d (clé %lld)", id, annee, accident->cle);
    afficherTitre(titre);
    printf("  Véhicules impliqués : %d   |   Personnes impliquées : %d\n",
           compterVehicules(accident->vehicules), nbVictimes);

    for (v = accident->vehicules; v != NULL; v = v->suivant) {
        printf("\n  " GRAS "Véhicule %u" RESET "  -  trajet : %s\n", v->id, libelleTrajet(v->trajet));
        printf("    Personnes (%d) :\n", compterVictimes(v->victimes));
        afficherVictimes(v->victimes);
    }
}

// menu CRASH_DATA 
void menuCrashData(const char* nomFichier) {
    Arbre* avl;
    Arbre* trouve;
    unsigned long nbAccidents;
    int annee, id;

    printf("Lecture du fichier \"%s\" en cours...\n", nomFichier);
    avl = lireDonneesCrash(nomFichier, &nbAccidents);
    printf(VERT "Lecture terminée : %lu accidents chargés." RESET "\n", nbAccidents);

    do {
        afficherTitre("CRASH_DATA - Recherche d'un accident");
        annee = lireEntier("  Année de l'accident (ou 0 pour quitter) : ", 0, 2100);
        if (annee != 0) {
            id = lireEntier("  Identifiant de l'accident (collision_id) : ", 0, 99999999);
            trouve = rechercheAVL(avl, construireCle(annee, id));
            if (trouve == NULL) {
                printf(ROUGE "\n  Aucun accident ne correspond à l'année %d et à l'identifiant %d."
                       RESET "\n", annee, id);
            } else {
                afficherAccident(trouve, annee, id);
            }
        }
    } while (annee != 0);

    libererAVL(avl);
    printf("Au revoir !\n");
}
