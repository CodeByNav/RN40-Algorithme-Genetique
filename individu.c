#include "individu.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

//fonction primitive
int estVide(individu a){
    return (a == NULL);
}

individu bitSuiv(individu indi){
    if(indi!=NULL){
        return indi->suivant;
    }
    else{
        return NULL;
    }
}

int bit(individu indi){
    if(estVide(indi)){
        return -1;
    }
    return indi->element;
}

individu individuVide(){ //prq ??
    return NULL;
}

int longIndividu(individu indi){
    if(estVide(indi)){//true
        return 0;
    }
    return 1 + longIndividu(bitSuiv(indi));
}

char TirerBitAleatoire(){
    Bit res = rand()%2; // donne 0 ou 1
    return res;
}

individu ajoutBit(individu indi, Bit bit){ 
    if(estVide(indi)){
        individu nouvBit = (individu)malloc(sizeof(*nouvBit));
        nouvBit->element = bit;
        nouvBit->suivant = NULL;
        return nouvBit;
    }

    indi->suivant = ajoutBit(bitSuiv(indi), bit);
    return indi;
}


//fonction du projet

individu initialiser_individu_iterative(int longIndiv){
    Bit b;
    individu nouvIndividu = individuVide();
    for(int i = 0; i<longIndiv; i++){
        b = TirerBitAleatoire();
        nouvIndividu = ajoutBit(nouvIndividu, b);
    }
    return nouvIndividu;
}

individu initialiser_individu_recursive(int longIndiv){
    if(longIndiv == 0){
        return individuVide();
    }
    Bit b = TirerBitAleatoire();
    individu nouvIndividu = ajoutBit(initialiser_individu_recursive(longIndiv-1), b);
    return nouvIndividu;
}

int decoder_individu(individu indi){
    double res = 0;
    while(!estVide(indi)){
        res = res * 2 + bit(indi);
        indi = bitSuiv(indi);
    }
    return res;
}

/*
individu croiser_deux_individus(individu indi1, individu indi2, float pCroise){
    individu nouvIndividu = individuVide();

    if((longIndividu(indi1) != longIndividu(indi2)) || (estVide(indi1) && estVide(indi2))){
        return nouvIndividu;
    }else{
        float p = (float)rand()/(float)(RAND_MAX);
        if(p < pCroise){
            nouvIndividu = ajoutBit(croiser_deux_individus(bitSuiv(indi1), bitSuiv(indi2), pCroise), bit(indi1));
        }else{
            nouvIndividu = ajoutBit(croiser_deux_individus(bitSuiv(indi1), bitSuiv(indi2), pCroise), bit(indi2));
        }

    }
}
*/

void croiser_deux_individus(individu indi1, individu indi2,individu *nouvIndividu1,individu *nouvIndividu2,float pCroise){

    if((longIndividu(indi1) != longIndividu(indi2)) || (estVide(indi1) && estVide(indi2))){
        return;
    }
    else{
        float p = (float)rand()/(float)(RAND_MAX); // si p<0.5 on échange
        if(p < pCroise){
            //on échange
            *nouvIndividu1 = ajoutBit(*nouvIndividu1, bit(indi2));
            *nouvIndividu2 = ajoutBit(*nouvIndividu2, bit(indi1));


        }else{
            //on échange pas
            *nouvIndividu1 = ajoutBit(*nouvIndividu1, bit(indi1));
            *nouvIndividu2 = ajoutBit(*nouvIndividu2, bit(indi2));
        }
        croiser_deux_individus(bitSuiv(indi1), bitSuiv(indi2),nouvIndividu1, nouvIndividu2, pCroise);

    }
}

float calcul_fitness(individu personne, float A, float B){
    //calcul de f1
    int longIndiv = longIndividu(personne);
    double x = decoder_individu(personne);
    double res = (x/pow(2,longIndiv))*(B-A)+A;
    double f1=-pow(res,2);
    return f1;
}





//fonction d'affichage pour tester le code
void afficher_individu(individu personne){
    if(estVide(personne)){
        printf("\n");
        return;
    }else{
        printf("%d", personne->element);
        afficher_individu(bitSuiv(personne));
    }
}

//definir supprimer individus

void supprimerIndividu(individu indi){
    if(estVide(indi)){
        return;
    }
    else{
        individu tempo;
        while(indi!=NULL){
            tempo=indi;
            indi=indi->suivant;
            free(tempo);
        }
    }
}