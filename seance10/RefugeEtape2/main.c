#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "animal.h"
#include "refuge.h"



int main(void) {

    Refuge *refuge;
    Animal *a1 = NULL;

    refuge = refuge_creer(5);
    if (refuge == NULL) {
        printf("Erreur d'allocation.");
        exit(EXIT_FAILURE);
    }


    a1 = animal_creer(10, "Max", "Chien");
    if (a1 == NULL) {
        printf("Erreur d'allocation.");
        exit(EXIT_FAILURE);
    }
    a1->poids = 25;
    a1->date_naissance.jour = 15;
    a1->date_naissance.mois = 7;
    a1->date_naissance.annee = 2022;
    a1->est_disponible = 0;

    animal_afficher(a1);

    refuge->animaux[ refuge->nbre_animaux ] = a1;
    refuge->nbre_animaux ++;
    //À remplace par l'appel à la fonction refuge_ajouter

    refuge_afficher(refuge);

    animal_liberer(a1);
    a1 = NULL;

    return 0;
}
