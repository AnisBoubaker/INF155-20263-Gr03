//
// Created by Anis Boubaker on 2026-11-24.
//

#ifndef REFUGEETAPE2_ANIMAL_H
#define REFUGEETAPE2_ANIMAL_H

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define TAILLE_MAX_ESPECE 20

typedef struct Date {
    int jour;
    int mois;
    int annee;
} Date;

typedef enum {
    PAS_DISPO,
    DISPO,
    DISPO_URGENCE,
    DISPO_2SEMAINES
} Disponibilite_Animal;

#define NB_MOIS_NOURRITURE 12
#define NB_JOURS_PAR_MOIS 31

typedef struct animal {
    int id;
    char *nom;
    char espece[TAILLE_MAX_ESPECE];
    Date date_naissance;
    double poids;
    Disponibilite_Animal est_disponible;
    double** nourriture; //Tableau dynamique 2D de doubles
} Animal;


Animal* animal_creer(int id, const char* nom, const char* espece);
void animal_liberer(Animal* animal);
void animal_afficher(const Animal* animal);
int animal_sauvegarder(const Animal* animal, FILE* fichier);
Animal* animal_ouvrir(FILE* fichier);

#endif //REFUGEETAPE2_ANIMAL_H
