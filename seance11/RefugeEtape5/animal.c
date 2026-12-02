//
// Created by Anis Boubaker on 2026-11-24.
//

#include "animal.h"

//Déclaration des prototypes de fonctions privées
/*
 *Le mot clé static devant le prototype: Fonction inaccessible depuis tout
 *autre fichier autre que ce fichier .c
 */
static double** allouer_tab2d_doubles(int nb_lignes, int nb_colonnes);
static void liberer_tab2d_double(double** tab, int nb_ligne)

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
    animal->nourriture = allouer_tab2d_doubles(NB_MOIS_NOURRITURE, NB_JOURS_PAR_MOIS);
    if (animal->nourriture == NULL) {
        animal_liberer(animal);
    }

    return animal;
}

//Destructeur
void animal_liberer(Animal* animal) {
    free(animal->nom);
    liberer_tab2d_double(animal->nourriture, NB_MOIS_NOURRITURE);
    animal->nom = NULL;
    free(animal);
}

void animal_afficher(const Animal* animal) {
    printf("[%d] %s (%s), Naissance: %d/%d/%d, %.2lf Kg, ",
        animal->id,
        animal->nom,
        animal->espece,
        animal->date_naissance.jour,
        animal->date_naissance.mois,
        animal->date_naissance.annee,
        animal->poids
        );
    switch (animal->est_disponible) {
        case PAS_DISPO: printf("Non disponible"); break;
        case DISPO: printf("Disponible"); break;
        case DISPO_URGENCE: printf("Disponible en urgence!"); break;
        case DISPO_2SEMAINES: printf("Disponible sous 2 semaines");break;
        default: printf("Disponibilite inconnue.");
    }
    printf("\n");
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

Animal* animal_ouvrir(FILE* fichier) {
    if (fichier == NULL) {
        return NULL;
    }
    Animal animal_lu; //Animal temporaire pour stocker les données lues
    char nom_temporaire[2000];
    animal_lu.nom = nom_temporaire;
    //animal_lu.nom = (char*)malloc(sizeof(char)*2000);

    int nb_champs_lus = fscanf(fichier, "%d,%[^,],%[^,],%d,%d,%d,%lf,%d",
        &animal_lu.id,
        animal_lu.nom,
        animal_lu.espece,
        &animal_lu.date_naissance.jour,
        &animal_lu.date_naissance.mois,
        &animal_lu.date_naissance.annee,
        &animal_lu.poids,
        &animal_lu.est_disponible
        );
    if (nb_champs_lus != 8) {
        //free(animal_lu.nom); //On dé-alloue le champs nom de animal_lu qui a été alloué dynamiquement.
        return NULL;
    }

    Animal* animal_retourne = NULL;
    animal_retourne = animal_creer(animal_lu.id, animal_lu.nom,
        animal_lu.espece);
    if (animal_retourne == NULL) {
        //free(animal_lu.nom);
        return NULL;
    }
    animal_retourne->date_naissance.jour = animal_lu.date_naissance.jour;
    animal_retourne->date_naissance.mois = animal_lu.date_naissance.mois;
    animal_retourne->date_naissance.annee = animal_lu.date_naissance.annee;
    animal_retourne->poids = animal_lu.poids;
    animal_retourne->est_disponible = animal_lu.est_disponible;

    //free(animal_lu.nom);
    return animal_retourne;
}

static double** allouer_tab2d_doubles(int nb_lignes, int nb_colonnes) {
    double** tab = NULL;

    tab = (double**)malloc(sizeof(double*)*nb_lignes);
    if (tab == NULL) {
        return NULL;
    }
    for (int i=0; i<nb_lignes; i++) {
        tab[i] = (double*)malloc(sizeof(double)*nb_colonnes);
        if (tab[i] == NULL) {
            for (int j=0; j<i; j++) {
                free(tab[j]);
            }
            free(tab);
            return NULL;
        }
    }
    return tab;
}

static void liberer_tab2d_double(double** tab, int nb_ligne) {
    for (int i=0; i<nb_ligne; i++) {
        free(tab[i]);
    }
    free(tab);
}

