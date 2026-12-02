#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int nb_lignes = 3;
    int nb_colonne = 4;

    int** tab2d = NULL;

    tab2d = (int**)malloc(sizeof(int*)*nb_lignes);
    if (tab2d == NULL) {
        printf("Erreur d'allocation\n");
        exit(EXIT_FAILURE);
    }
    for (int i=0; i<nb_lignes; i++) {
        //tab2d[i] = (int*)malloc(sizeof(int)*nb_colonne);
        tab2d[i] = (int*)calloc(nb_colonne, sizeof(int));
        //Différence: calloc remplit l'espace réservé de 0
        if (tab2d[i] == NULL) {
            for (int j=0; j<i; j++) {
                free(tab2d[j]);
                tab2d[j] = NULL;
            }
            free(tab2d);
            tab2d = NULL;
        }
    }

    for (int i=0; i<nb_lignes; i++) {
        for (int j=0; j<nb_colonne; j++) {
            tab2d[i][j] = i+5 * j;
        }
    }

    for (int i=0; i<nb_lignes; i++) {
        for (int j=0; j<nb_colonne; j++) {
            printf("%-10d", tab2d[i][j]); //Le tout sur 10 caracteres, remplit avec des espaces sur la droite
        }
        printf("\n");
    }

    return 0;
}
