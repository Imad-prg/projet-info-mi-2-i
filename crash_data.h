#ifndef CRASH_DATA_H
#define CRASH_DATA_H

#include <stdio.h>
#include "csv.h"
#include "avl.h"

Arbre* lireDonneesCrash(const char* nomFichier, unsigned long* nbAccidents);

#endif
