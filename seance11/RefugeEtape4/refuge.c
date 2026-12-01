//
// Created by Anis Boubaker on 2026-11-24.
//

#include "refuge.h"

#define INCREMENT_AGRANDISSEMENT 5

Refuge* refuge_creer(int capacite_initiale) {
    Refuge* refuge;

    refuge = (Refuge*) malloc(sizeof(Refuge));
    if (refuge == NULL) {
        return NULL;
    }

    refuge->animaux = (Animal**)malloc(sizeof(Animal*)*capacite_initiale);
    if (refuge->animaux == NULL) {
        free(refuge);
        return NULL;
    }
    refuge->capacite = capacite_initiale;
    refuge->nbre_animaux = 0;

    return refuge;
}

void refuge_liberer(Refuge *refuge) {
    //On libere les animaux du tableau avant de détruire le tableau lui meme
    for (int i=0; i<refuge->nbre_animaux; i++) {
        animal_liberer(refuge->animaux[i]);
    }
    free(refuge->animaux);
    refuge->animaux = NULL;
    free(refuge);
}

//Crée la fonction refuge_ajouter(Animal *a)
//Ajouter l'animal à la liste des animaux du refuge
//Agrandir le tableau des animaux (incrément de 5) si le tableau
//a atteint sa capacité maximale
//Retourner vrai si l'animal a bien été ajouté, faux sinon (dans le cas où le tableau n'a pas pu être agrandi.
int refuge_ajouter(Refuge* refuge, const Animal *animal) {
    if (refuge==NULL || animal==NULL) {
        return 0;
    }
    if (refuge->nbre_animaux>=refuge->capacite) {
        //Agrandir le tableau d'animaux
        Animal** nouvelle_adresse = NULL;
        nouvelle_adresse = (Animal**)realloc(refuge->animaux,
            sizeof(Animal*) * (refuge->capacite+INCREMENT_AGRANDISSEMENT));
        if (nouvelle_adresse==NULL) {
            return 0;
        }
        refuge->animaux = nouvelle_adresse;
        refuge->capacite += INCREMENT_AGRANDISSEMENT;
    }
    refuge->animaux[refuge->nbre_animaux] = (Animal*)animal;
    refuge->nbre_animaux++;
    return 1;
}

void refuge_afficher(Refuge *refuge) {
    printf("Nombre d'animaux: %d / %d\n",
        refuge->nbre_animaux,
        refuge->capacite);
    printf("*** LISTE DES ANIMAUX: ***\n");
    for (int i=0; i<refuge->nbre_animaux; i++) {
        animal_afficher(refuge->animaux[i]);
    }
}

int refuge_sauvegarder(const Refuge* refuge, const char *nom_fichier) {
    FILE* fichier = NULL;
    if (refuge==NULL) {
        return 0;
    }
    fichier = fopen(nom_fichier, "w");
    if (fichier==NULL) {
        return 0;
    }
    fprintf(fichier, "%d\n", refuge->nbre_animaux);
    for (int i=0; i< refuge->nbre_animaux; i++) {
        animal_sauvegarder(refuge->animaux[i], fichier);
    }
    fclose(fichier);
    return 1;
}

Refuge* refuge_ouvrir(const char* nom_fichier) {
    FILE* fichier = NULL;

    fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        return NULL;
    }

    int nb_animaux;
    fscanf(fichier, "%d", &nb_animaux);

    Refuge* refuge;

    refuge = refuge_creer(nb_animaux);
    if (refuge == NULL) {
        fclose(fichier);
        return NULL;
    }

    for (int i=0; i<nb_animaux; i++) {
        Animal* nouvel_animal;
        nouvel_animal = animal_ouvrir(fichier);
        if (nouvel_animal == NULL) {
            refuge_liberer(refuge);
            fclose(fichier);
            return NULL;
        }
        if (! refuge_ajouter(refuge, nouvel_animal) ) {
            refuge_liberer(refuge);
            fclose(fichier);
            return NULL;
        }
    }
    return refuge;
}
