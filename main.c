#include "population.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(){
    srand((unsigned int)time(NULL));

    //Params
    /*A et B pour le calcul de la fitness sont à modifier directement dans population.h*/
    int taillePop = 20;
    int longIndiv = 8;
    float pCroise = 0.5;
    int tauxSelection = 20;
    int tSelect = taillePop * tauxSelection / 100;
    int nGen = 10;
    Population population=initialiser_population(taillePop, longIndiv);
    printf("population initiale\n");
    afficher_population(population);
    Population nouvellePopulation=NULL;

    for(int i=0;i<nGen; i++){
        printf("on croise la population n° %d\n",i+1);
        nouvellePopulation=croiserPopulation(population, pCroise);
        if(nouvellePopulation == NULL){
        supprimerPopulation(population);
        return 1;
            }
        printf("nouvelle population \n");
        afficher_population(nouvellePopulation);

        // on lièbère l'ancienne population
        supprimerPopulation(population);
        
        // ont yrie la nouvelle population
        printf("on a trié la population :\n");

        nouvellePopulation=trier_population(nouvellePopulation);
        afficher_population(nouvellePopulation);

        // on selectionne les meilleurs individus et prépare nvll gen
        population=selectionnerMeilleursIndividus(nouvellePopulation,tSelect);
        if(population == NULL){
        supprimerPopulation(nouvellePopulation);
        return 1;}
        printf("nouvelle population\n");
    }

    //le meilleur individu de la population
    printf("dernière population \n");
    afficher_population(population);    
    individu meilleurIndividu=niemeIndividu(population, 0);
    printf("le meilleur individu est \n");
    afficher_individu(meilleurIndividu);
    printf("sa valeur decimale : %d\n",decoder_individu(population->indi));
    printf("sa fitness : %f\n", population->scoreFitness);
    
    //free
    supprimerPopulation(population);

    return 0;
}