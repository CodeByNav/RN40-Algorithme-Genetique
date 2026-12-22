#ifndef POPULATION_H
#define POPULATION_H

#include <stdio.h>
#include <stdlib.h>
#include "individu.h"


#define A -1
#define B 1

#define A2 0.1
#define B2 5

typedef struct pop{
    individu indi;
    double scoreFitness;//qualité de l'individu
    struct pop *suivant; // pointeur vers l'individu suivant

} elements;

typedef elements *Population;

Population initialiser_population(int taillePop, int longIndiv);
Population creerMaillonPopulation();
Population restePopulation(Population population);

Population ajoutIndividu(Population population, individu indi);
Population trier_population(Population population);
int estVidePopulation(Population population);
void afficher_population(Population population);
int taillePopulation(Population population);
void supprimerPopulation(Population population);
void recopierIndividu(individu destination, individu source);
Population selectionnerMeilleursIndividus(Population population, int tSelect);
Population croiserPopulation(Population population,float pCroise); 
individu niemeIndividu(Population population, int numero);

#endif