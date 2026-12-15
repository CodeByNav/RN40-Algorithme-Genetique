#include "population.h"

Population CreerPopulationVide(){
    Population nouvPopulation = (Population)malloc(sizeof(elements));
    nouvPopulation->indi = NULL;
    nouvPopulation->suivant = NULL;
    return nouvPopulation;
}

int estVidePopulation(Population popu){
    return popu == NULL;
}

Population initialiser_population(int taillepop, int longIndiv){
    if(taillepop > 0){
        Population nouvPopulation = CreerPopulationVide();
        individu nouvIndividu = initialiser_individu_recursive(longIndiv);
        nouvPopulation->indi = nouvIndividu;
        nouvPopulation->scoreFitness=calcul_fitness(nouvIndividu, A, B);
        nouvPopulation->suivant = initialiser_population(taillepop - 1, longIndiv);
        return nouvPopulation;
    }else{
        return NULL;
    }
}

Population restePopulation(Population population){
    if(estVidePopulation(population)){
        return NULL;
    }
    else{
        return population->suivant;
    }
}

Population ajoutIndividu(Population population, individu indiv){
    Population nvPopulation = CreerPopulationVide();
    nvPopulation->indi=indiv;
    nvPopulation->scoreFitness=calcul_fitness(indiv,A,B);
    nvPopulation->suivant=NULL;
    if(estVidePopulation(population)){
        return nvPopulation;
    }
    Population tempo=population;
    while(tempo->suivant !=NULL){
        tempo=tempo->suivant;
    }

    tempo->suivant=nvPopulation;
    return population;
}


Population trier_population(Population population){
    
    if(estVidePopulation(population)){
        return population;
    }

    else if(population->suivant==NULL){//un elt
        return population;
    }
    else{
        //init 2 listes
        Population pivot=population;
        Population plusPetit = NULL;
        Population plusGrand = NULL;
        Population tempo=population->suivant;

        while(tempo!=NULL){
            if(tempo->scoreFitness<=pivot->scoreFitness){
                plusPetit=ajoutIndividu(plusPetit,tempo->indi);
            }
            else{
                plusGrand=ajoutIndividu(plusGrand,tempo->indi);
            }
            tempo=tempo->suivant;
        }
        plusPetit=trier_population(plusPetit);
        plusGrand=trier_population(plusGrand);

        //pour les raccorder; ordre décroissant
        Population tempo2=plusGrand;
        if(tempo2==NULL){
            pivot->suivant=plusPetit;
            return pivot;
        }
        else{
            while(tempo2->suivant!=NULL){
            tempo2=tempo2->suivant;
        }
        tempo2->suivant=pivot;
        pivot->suivant=plusPetit;
        return plusGrand;

        }
        
    }
}


void afficher_population(Population population){
    Population tempo = population;
    int i = 1;
    while(tempo != NULL){
        printf("individu n°%d : ", i);
        afficher_individu(tempo->indi);
        printf("fitness : %f\n\n", tempo->scoreFitness);
        tempo = tempo->suivant;
        i++;
    }
}
