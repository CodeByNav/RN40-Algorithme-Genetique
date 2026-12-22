#include "population.h"
#include <stdio.h>
#include "population.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(){

    srand((unsigned int)time(NULL));

    // Paramètres à modifier pour les différents tests
    int taillePop = 5;
    int longIndiv = 8;
    float pCroise = 0.5;
    int tSelect = 2;

    // 1. Initialisation de la population

    printf("\n===== POPULATION INITIALE =====\n");

    Population pop = initialiser_population(taillePop, longIndiv);

    afficher_population(pop);

    printf("Taille de la population : %d\n", taillePopulation(pop));


    // 2. Croisement de la population

    Population pop2 = croiserPopulation(pop, pCroise);

    if(pop2 == NULL){
        fprintf(stderr, "Erreur de croisement\n");
        supprimerPopulation(pop);
        return 1;
    }

    printf("\n===== APRES CROISEMENT =====\n");

    afficher_population(pop2);

    if(taillePopulation(pop2) == taillePop){
        printf("TEST taille population : OK\n");
    }
    else{
        printf("TEST taille population : ERREUR\n");
    }
    // Vérification de la longueur des individus

    Population tempo = pop2;
    int longueurCorrecte = 1;

    while(tempo != NULL){
        if(longIndividu(tempo->indi) != longIndiv){
            longueurCorrecte = 0;
        }
        tempo = tempo->suivant;
    }
    if(longueurCorrecte == 1){
        printf("TEST longueur individus : OK\n");
    }
    else{
        printf("TEST longueur individus : ERREUR\n");
    }
    // 3. Tri de la population
    pop2 = trier_population(pop2);
    printf("\n===== APRES TRI =====\n");
    afficher_population(pop2);
    // Vérification de l'ordre décroissant
    tempo = pop2;
    int triCorrect = 1;

    while(tempo != NULL && tempo->suivant != NULL){

        if(tempo->scoreFitness < tempo->suivant->scoreFitness){
            triCorrect = 0;
        }

        tempo = tempo->suivant;
    }
    if(triCorrect == 1 && taillePopulation(pop2) == taillePop){
        printf("TEST tri decroissant : OK\n");
    }
    else{
        printf("TEST tri decroissant : ERREUR\n");
    }
    // 4. Tri d'une population déjà triée
    printf("\n===== DEUXIEME TRI =====\n");
    pop2 = trier_population(pop2);
    afficher_population(pop2);
    // 5. Sélection des meilleurs individus
    printf("\n===== APRES SELECTION =====\n");
    Population resultat = selectionnerMeilleursIndividus(pop2, tSelect);
    if(resultat == NULL){
        fprintf(stderr, "Erreur de selection\n");
        supprimerPopulation(pop);
        supprimerPopulation(pop2);
        return 1;
    }
    pop2 = resultat;
    afficher_population(pop2);
    printf("Taille apres selection : %d\n", taillePopulation(pop2));
    // Vérification de la recopie cyclique
    tempo = pop2;
    int cpt = 0;
    int selectionCorrecte = 1;

    while(tempo != NULL){
        individu reference = niemeIndividu(pop2, cpt % tSelect);
        if(decoder_individu(tempo->indi) != decoder_individu(reference)){
            selectionCorrecte = 0;
        }
        tempo = tempo->suivant;
        cpt++;
    }
    if(selectionCorrecte == 1 && cpt == taillePop){
        printf("TEST selection : OK\n");
    }
    else{
        printf("TEST selection : ERREUR\n");
    }

    // 6. Affichage du meilleur individu
    printf("\n===== MEILLEUR INDIVIDU =====\n");
    afficher_individu(pop2->indi);
    printf("Valeur decimale : %d\n", decoder_individu(pop2->indi));
    printf("Fitness : %f\n", pop2->scoreFitness);
    // 7. Vérification de la population initiale
    printf("\n===== VERIFICATION POPULATION INITIALE =====\n");
    afficher_population(pop);
    // 8. Vérification de l'indépendance des individus
    printf("\n===== TEST INDEPENDANCE DES INDIVIDUS =====\n");
    printf("Avant modification :\n");
    afficher_population(pop2);
    // Inversion du premier bit du premier individu
    Bit ancienBit = pop2->indi->element;
    pop2->indi->element = 1 - ancienBit;
    printf("Apres modification du premier bit :\n");
    afficher_population(pop2);
    // Restauration du bit initial
    pop2->indi->element = ancienBit;
    printf("\n===== TEST POPULATION VIDE =====\n");
    Population vide = trier_population(NULL);
    if(vide == NULL){
        printf("TEST tri population vide : OK\n");
    }
    else{
        printf("TEST tri population vide : ERREUR\n");
    }
    printf("\n===== TEST UN SEUL INDIVIDU =====\n");
    Population unique = initialiser_population(1, longIndiv);
    unique = trier_population(unique);
    afficher_population(unique);
    if(taillePopulation(unique) == 1){
        printf("TEST tri un individu : OK\n");
    }
    else{
        printf("TEST tri un individu : ERREUR\n");
    }
    // 11. Libération de la mémoire
    supprimerPopulation(pop);
    supprimerPopulation(pop2);
    supprimerPopulation(unique);
    printf("\n===== FIN DES TESTS =====\n");
    return 0;
}