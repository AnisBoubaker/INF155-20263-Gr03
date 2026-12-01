//
// Created by Anis Boubaker on 2026-11-24.
//

#include "animal.h"

// Constructeur d'un animal
Animal* animal_creer(int id, const char* nom, const char* espece) {
    Animal *animal = NULL;

    if (strlen(espece) > TAILLE_MAX_ESPECE-1) {
        return NULL;
    }

    animal = (Animal*)malloc(sizeof(Animal));
    if (animal == NULL) {
        return NULL;
    }
    animal->id = id;
    animal->nom = (char*)malloc((strlen(nom)+1)*sizeof(char));
    if (animal->nom == NULL) {
        free(animal);
        animal = NULL; //Pas nécessaire car on quitte la fonction de toute façon
        return NULL;
    }
    strcpy(animal->nom, nom);

    strcpy(animal->espece, espece);

    return animal;
}

//Destructeur
void animal_liberer(Animal* animal) {
    free(animal->nom);
    animal->nom = NULL;
    free(animal);
}

void animal_afficher(const Animal* animal) {
    printf("[%d] %s (%s), Naissance: %d/%d/%d, %.2lf Kg, %s\n",
        animal->id,
        animal->nom,
        animal->espece,
        animal->date_naissance.jour,
        animal->date_naissance.mois,
        animal->date_naissance.annee,
        animal->poids,
        animal->est_disponible?"Disponible":"Non disponible"
        );
}

int animal_sauvegarder(const Animal* animal, FILE* fichier) {
    if (animal == NULL || fichier == NULL) {
        return 0;
    }
    fprintf(fichier, "%d,%s,%s,%d,%d,%d,%.2lf,%d\n",
        animal->id,
        animal->nom,
        animal->espece,
        animal->date_naissance.jour,
        animal->date_naissance.mois,
        animal->date_naissance.annee,
        animal->poids,
        animal->est_disponible
    );
    return 1;
}