#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "animal.h"
// typedef struct refuge {
//     Animal **animaux;
//     int nbre_animaux; //Taille effective
//     int capacite; //Taille maximale (variable à travers des realloc)
// } Refuge;


int main(void) {

    Animal *a1 = NULL;

    a1 = animal_creer(10, "Max", "Chien");
    if (a1 == NULL) {
        printf("Erreur d'allocation.");
        exit(EXIT_FAILURE);
    }
    a1->poids = 25;

    animal_liberer(a1);
    a1 = NULL;

    return 0;
}
