//
// Created by Anis Boubaker on 2026-11-24.
//

#include "refuge.h"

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
int refuge_ajouter(const Animal *animal) {
    return 0;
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