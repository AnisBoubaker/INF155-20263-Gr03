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

#endif //REFUGEETAPE2_REFUGE_H
