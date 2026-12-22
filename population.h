#ifndef POPULATION_H
#define POPULATION_H

#include <stdio.h>
#include <stdlib.h>
#include "individu.h"

#define pCroise 0.5
#define A -1
#define B 1

typedef struct pop{
    individu indi; // pointeur vers le premier individu de la population
    double scoreFitness;
    struct pop *suivant; // pointeur vers la population suivante

} elements;

typedef elements *Population;

int estVidePopulation(Population popu);
Population initialiser_population(int taillePop, int longIndiv);
//Population tetePopulation(Population population);

Population restePopulation(Population population);

Population ajoutIndividu(Population population, individu indi);
Population trier_population(Population population);

Population meilleur_individu(Population population, int tselect);

Population croiser_population(Population population, float pCroise);

int estVidePopulation(Population population);
Population initialiser_population(int nbIndividus,int longIndiv);
void afficher_population(Population population);
int taillePopulation(Population population);
void supprimerPopulation(Population population); ////à faire
void recopierIndividu(individu destination, individu source);
Population selectionnerMeilleursIndidividus(Population population, int tSelect);
Population croiserPopulation(Population population); 
individu niemeIndividu(Population population, int numero);

#endif