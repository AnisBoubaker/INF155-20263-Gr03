#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Date {
    int jour;
    int mois;
    int annee;
} Date;

typedef struct animal {
    int id;
    char *nom;
    char espece[20];
    Date date_naissance;
    double poids;
    int est_disponible;
} Animal;

typedef struct refuge {
    Animal **animaux;
    int nbre_animaux; //Taille effective
    int capacite; //Taille maximale (variable à travers des realloc)
} Refuge;


int main(void) {
    Refuge mon_refuge;
    mon_refuge.nbre_animaux = 0;
    mon_refuge.capacite = 10;
    mon_refuge.animaux = (Animal**)malloc(mon_refuge.capacite * sizeof(Animal*));
    if (mon_refuge.animaux == NULL) {
        printf("Erreur d'allocation.\n");
        mon_refuge.capacite = 0;
    }

    Animal max;
    max.id = 1;
    max.nom = (char*)malloc((strlen("Max")+1) * sizeof(char));
    strcpy(max.nom, "Max");
    strcpy(max.espece, "Chien");
    max.date_naissance.jour = 15;
    max.date_naissance.mois = 2;
    max.date_naissance.annee = 2020;
    max.poids = 40.5;
    max.est_disponible = 1;

    //Ajout de max au refuge
    if (mon_refuge.capacite > mon_refuge.nbre_animaux) {
        mon_refuge.animaux[ mon_refuge.nbre_animaux ] = &max;
        mon_refuge.nbre_animaux ++;
    }

    return 0;
}
