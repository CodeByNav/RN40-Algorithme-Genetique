#ifndef INDIVIDU_H
#define INDIVIDU_H

#include <stdlib.h>
#include <stdio.h>

typedef unsigned char Bit; // valeur du bit
typedef struct elem{// individu codé du poid fort au faible
    Bit element; // contient le bit 
    struct elem* suivant; // pour accéder à l'élément suivant
}element;

typedef element *individu;

//Individu
int estVide(individu a);
individu bitSuiv(individu indi);
int bit(individu indi);
individu individuVide();
int longIndividu(individu indi);
Bit TirerBitAleatoire();
individu ajoutBit(individu indi, Bit bit);
individu initialiser_individu_iterative(int longIndiv);
individu initialiser_individu_recursive(int longIndiv);
int decoder_individu(individu personne);// binaire->entier
void croiser_deux_individus(individu indi1, individu indi2,individu *nouvIndividu1, individu *nouvIndividu2,float pCroise);
void recopierIndividu(individu destination, individu source);
float calcul_fitness(individu personne, float A, float B);//calcul la qualité de l'individu
float calcul_fitness2(individu personne, float A2, float B2);//calcul la qualité de l'individu n°2
void supprimerIndividu(individu indi);


//fonction affichage pour test
void afficher_individu(individu personne);


#endif
