#include "individu.h"
#include <stdlib.h>

//fonction primitive
int estVide(individu a){
    return (a == NULL);
}

individu bitSuiv(individu indi){
    return indi->suivant;
}

int bit(individu indi){
    return indi->element;
} 

individu individuVide(){
    return NULL;
}

int longIndividu(individu indi){
    if(estVide(indi)){
        return 0;
    }
    return 1 + longIndividu(individuSuiv(indi));
}

char TirerBitAleatoire(){
    Bit res = rand()%2;
    return res;
}

individu ajoutBit(individu indi, char bit){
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

double decoder_individu(individu indi){
    double res = 0;
    while(!estVide(indi)){
        res = res * 2 + bit(indi);
        indi = bitSuiv(indi);
    }
    return res;
}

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

float calcul_fitness(individu personne, float A, float B){
    int longIndiv = longIndividu(personne);
    double x = decoder_individu(personne);
    double res = (x/pow(2,longIndiv))*(B-A)+A;
    return res;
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

