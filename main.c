#include "population.h"
#include <stdio.h>


int main(){
    srand((unsigned int) time(NULL));

    individu ind1 = initialiser_individu_iterative(8);
    afficher_individu(ind1);
    printf("\n");
    individu ind2 = initialiser_individu_recursive(8);
    afficher_individu(ind2);
    printf("\n");
    printf("valeur Decimal indi1: %d\n", decoder_individu(ind1));
    printf("sa valeur de fitness est :%f\n",calcul_fitness(ind1, -1, 1));

    printf("valeur Decimal indi2: %d\n", decoder_individu(ind2));
    printf("sa valeur de fitness est :%f\n",calcul_fitness(ind2, -1, 1));


    individu enfant1 = NULL;
    individu enfant2 = NULL;
    
    croiser_deux_individus(ind1, ind2, &enfant1, &enfant2, 0.5);
    printf("enfant 1\n");
    afficher_individu(enfant1);
    printf("sa valeur de fitness est :%f\n",calcul_fitness(enfant1, -1, 1));

    printf("enfant 2\n");

    afficher_individu(enfant2);
    printf("sa valeur de fitness est :%f\n",calcul_fitness(enfant2, -1, 1));

    printf("\n\n\n");
    printf("test pour population\n");

    int taillePop = 5;
    int longIndiv = 8;
    Population pop = initialiser_population(taillePop, longIndiv);
    printf("\n= avant le trie\n");
    afficher_population(pop);
    pop = trier_population(pop);

    printf("\n===après le tri==\n");
    afficher_population(pop);
    
    return 0;
}
