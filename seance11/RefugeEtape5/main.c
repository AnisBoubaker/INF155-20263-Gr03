#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "animal.h"
#include "refuge.h"

//Déclaration énumération
typedef enum Mois {
    JANVIER = 1,
    FEVRIER,
    MARS,
    AVRIL,
    NOVEMBRE = 11,
    DECEMBRE
} Mois;


int main(void) {

    // Mois mois_courant;
    // mois_courant = DECEMBRE;
    // printf("Le mois courant: %d\n", mois_courant);

    Refuge *refuge;

    refuge = refuge_ouvrir("../mon_refuge.txt");
    if (refuge == NULL) {
        printf("Erreur d'ouverture.\n");
        exit(EXIT_FAILURE);
    }

    refuge_afficher(refuge);

    // Animal* a3 = animal_creer(56, "Jean-Claude", "Tarantule");
    // a3->date_naissance.jour = 13;
    // a3->date_naissance.mois = 1;
    // a3->date_naissance.annee = 2026;
    // a3->poids = 0.5;
    // a3->est_disponible = 1;
    // refuge_ajouter(refuge, a3);
    //
    // refuge_sauvegarder(refuge, "../mon_refuge.txt");

    return 0;
}
