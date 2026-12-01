//
// Created by Anis Boubaker on 2026-11-24.
//

#ifndef REFUGEETAPE2_REFUGE_H
#define REFUGEETAPE2_REFUGE_H

#include "animal.h"

typedef struct refuge {
    Animal **animaux;
    int nbre_animaux; //Taille effective
    int capacite; //Taille maximale (variable à travers des realloc)
} Refuge;

Refuge* refuge_creer(int capacite_initiale);
void refuge_liberer(Refuge *refuge);
void refuge_afficher(Refuge *refuge);
int refuge_ajouter(Refuge* refuge, const Animal *animal);
int refuge_sauvegarder(const Refuge* refuge, const char *nom_fichier);
Refuge* refuge_ouvrir(const char* nom_fichier);

#endif //REFUGEETAPE2_REFUGE_H
