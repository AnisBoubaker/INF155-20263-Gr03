#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "animal.h"
#include "refuge.h"



int main(void) {

    Refuge *refuge;
    Animal *a1 = NULL;

    refuge = refuge_creer(1);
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



    //À remplace par l'appel à la fonction refuge_ajouter
    refuge_ajouter(refuge, a1);

    Animal *a2;
    a2 = animal_creer(12, "Minou", "Chat");
    a2->poids = 5;
    a2->date_naissance.jour = 3;
    a2->date_naissance.mois = 11;
    a2->date_naissance.annee = 2025;
    a2->est_disponible = 1;

    refuge_ajouter(refuge, a2);

    refuge_afficher(refuge);

    refuge_sauvegarder(refuge, "../mon_refuge.txt");

    return 0;
}
