#include "population.h"
#include "individu.h"
#include <stdio.h>
#include <stdlib.h>

Population CreerPopulationVide(){
    Population nouvPopulation = (Population)malloc(sizeof(elements));
    nouvPopulation->indi = NULL;
    nouvPopulation->suivant = NULL;
    return nouvPopulation;
}

int estVidePopulation(Population popu){
    return popu == NULL;
}

Population initialiser_population(int taillepop, int longIndiv){//il faut init individus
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
        Population tempo2;

        pivot->suivant=NULL;

        while(tempo!=NULL){
            tempo2=tempo->suivant;

            if(tempo->scoreFitness<=pivot->scoreFitness){
                tempo->suivant=plusPetit;
                plusPetit=tempo;
            }
            else{
                tempo->suivant=plusGrand;
                plusGrand=tempo;
            }
            tempo=tempo2;
        }
        plusPetit=trier_population(plusPetit);
        plusGrand=trier_population(plusGrand);

        //pour les raccorder; ordre décroissant
        pivot->suivant=plusPetit;
        tempo2=plusGrand;

        if(tempo2==NULL){
            return pivot;
        }
        else{
            while(tempo2->suivant!=NULL){
                tempo2=tempo2->suivant;
            }
            tempo2->suivant=pivot;
            return plusGrand;
        }}}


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
int taillePopulation(Population population){
    if(estVidePopulation(population)){
        return 0;
    }
    return 1+taillePopulation(restePopulation(population));
}

void supprimerPopulation(Population population){
    if(estVidePopulation(population)){
        return;
    }
    else{
        Population tempo;
        while(population!=NULL){
            tempo=population;
            population=population->suivant;
            supprimerIndividu(tempo->indi);
            free(tempo);
        }
    }
}

void recopierIndividu(individu destination, individu source){
    if(destination != NULL && source != NULL){
        destination->element = source->element;
        recopierIndividu(destination->suivant, source->suivant);
    }
}

Population selectionnerMeilleursIndividus(Population population, int tSelect){
    if(tSelect<=0){
        
        fprintf(stderr, "tSelect doit être strictement positif\n");
        return NULL;
    }
    else if(tSelect>taillePopulation(population)){
        
        fprintf(stderr, "Sélection impossible, tSelect est plus rand que la taille de la population\n");
        return NULL;
    }
    else{
        
        Population tempo1=population; //pour suivre population 
        Population tempo2=population; // pour suivre tSelect
        int cpt=0;
        //individu à partir duquel on va modif
        while(cpt<tSelect){
            
            tempo1=tempo1->suivant;
            cpt++;
        }
        

        cpt=0;
        while(tempo1!=NULL){
            
            
            if(cpt==tSelect){
                cpt=0;
                tempo2=population;
            }
                tempo1->scoreFitness=tempo2->scoreFitness;
                recopierIndividu(tempo1->indi, tempo2->indi);
                tempo1=tempo1->suivant;
                tempo2=tempo2->suivant;
                cpt++;
        }
        return population;
    }
}

individu niemeIndividu(Population population, int numero){
    if(estVidePopulation(population)){
        return NULL;
    }
    Population tempo= population;
    int cpt=0;
    while(cpt!=numero){
        tempo=tempo->suivant;
        cpt++;
    }
    return tempo->indi;
}


Population croiserPopulation(Population population,float pCroise){//croiser 2 individus de la pop
    if(estVidePopulation(population)){
        return NULL;
    }
    int taille=taillePopulation(population);
    if(taille<2){
        fprintf(stderr,"pas possible de croiser; la population es trop petite\n");
        return NULL;
    }
    int nbBinome=taille/2;
    int impair=taille%2;

    Population nouvellePopulation=NULL;
    int pos1;
    int pos2;
    
    while (nbBinome>0){
        pos1=rand()%taille;
        pos2=rand()%taille;

        while(pos1==pos2){
            pos2=rand()%taille;
        }
        individu individuARecopie1=niemeIndividu(population,pos1);// premier individu
        individu individuARecopie2=niemeIndividu(population,pos2);//2e individu

        individu nouveauIndividu1=NULL; //individu en tete de la nouvelle population
        individu nouveauIndividu2 = NULL;
        
        croiser_deux_individus(individuARecopie1, individuARecopie2, &nouveauIndividu1, &nouveauIndividu2, pCroise);
        nouvellePopulation = ajoutIndividu(nouvellePopulation,nouveauIndividu1);
        nouvellePopulation = ajoutIndividu(nouvellePopulation, nouveauIndividu2);
        nbBinome--;
        }

    //si nb popultion impair
    if(impair==1){
        pos1=rand()%taille;
        pos2=rand()%taille;
        while(pos1==pos2){
            pos2=rand()%taille;
        }
        individu nouveauIndividu1=NULL; //individu en tete de la nouvelle population
        individu nouveauIndividu2 = NULL;
        individu individuARecopie1=niemeIndividu(population,pos1);// premier individu
        individu individuARecopie2=niemeIndividu(population,pos2);//2e individu
        
        croiser_deux_individus(individuARecopie1, individuARecopie2, &nouveauIndividu1, &nouveauIndividu2,  pCroise);

        int choix_random=rand()%2;
        if(choix_random==0){
            //on retient le premier enfant
            nouvellePopulation=ajoutIndividu(nouvellePopulation,nouveauIndividu1);
            supprimerIndividu(nouveauIndividu2);
        }
        else{
            //on retient le 2e enfant
            nouvellePopulation=ajoutIndividu(nouvellePopulation,nouveauIndividu2);
            supprimerIndividu(nouveauIndividu1);
            
        }
    }

    return nouvellePopulation;

}

