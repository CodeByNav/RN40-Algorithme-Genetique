#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

typedef char Bit; // valeur du bit
typedef struct elem{// individu codé du poid fort au faible
    Bit element; // contient le bit 
    struct elem* suivant; // pour accéder à l'élément suivant
}element;

typedef element *individu;

individu initialiser_individu_iterative(int longIndiv);
individu initialiser_individu_recursive(int longIndiv);
double decoder_individu(individu personne);// binaire->decimal
individu croiser_deux_individus(individu individu1,individu individu2, float pCroise); // donne un nouveau individu en croisant deux autres selon probabilité pCroise
float calcul_fitness(individu personne, float A, float B);//calcul la qualité de l'individu



//fonction affichage pour test
void afficher_individu(individu personne);
