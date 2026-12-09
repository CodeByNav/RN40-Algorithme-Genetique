#include "population.h"

pop populationVide(){
    pop nouvPopulation = (population*)malloc(sizeof(population));
    nouvPopulation->tete = NULL;
    nouvPopulation->suivant = NULL;
    return nouvPopulation;
}

int pop_estVide(pop popu){
    return popu == NULL;
}

pop initialiser_population(int taillepop, int longIndiv){
    pop nouvPopulation = populationVide();

    if(taillepop != 0){
        individu nouvIndividu = initialiser_individu_recursive(longIndiv);
        nouvPopulation->tete = nouvIndividu;
        nouvPopulation->suivant = initialiser_population(taillepop - 1, longIndiv);
        return nouvPopulation;
    }else{
        return nouvPopulation;
    }
}

