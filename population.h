#include <stdio.h>
#include <stdlib.h>
#include "individu.h"

typedef struct pop{
    element* tete; // pointeur vers le premier individu de la population
    struct pop *suivant; // pointeur vers la population suivante
} population;

typedef population *pop;

pop initialiser_population(int taillePop, int longIndiv);

pop trier_population(pop popu, float A, float B);

pop meilleur_individu(pop popu, int tselect);

pop croiser_population(pop popu, float pCroise);