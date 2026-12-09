#include "individu.h"




int main(){
    srand((unsigned int) time(NULL));

    individu ind1 = initialiser_individu_iterative(4);
    afficher_individu(ind1);
    printf("\n");
    individu ind2 = initialiser_individu_recursive(4);
    afficher_individu(ind2);
    printf("\n");
    printf("Decimal: %f\n", decoder_individu(ind1));
    printf("Decimal: %f\n", decoder_individu(ind2));

    afficher_individu(croiser_deux_individus(ind1, ind2, 0.5));

    return 0;
}