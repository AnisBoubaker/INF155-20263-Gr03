#include <stdio.h>
#include <stdlib.h>

int main(void) {

    FILE* mon_fichier = fopen("../demo.txt", "r");
    if (mon_fichier == NULL) {
        printf("Erreur d'ouverture du fichier\n");
        exit(EXIT_FAILURE);
    }

    // char c;
    // while ((c = (char)fgetc(mon_fichier)) != EOF) {
    //     printf("%c", c);
    // }

    char buffer[1000];
    while (fgets(buffer, 1000, mon_fichier) != NULL) {
        printf("%s", buffer);
    }
    fclose(mon_fichier);

    FILE* fichier_notes = fopen("../notes.txt", "r");
    if (fichier_notes==NULL) {
        printf("Erreur d'ouverture du fichier\n");
        exit(EXIT_FAILURE);
    }
    double notes[4];
    char prenom[100];
    char nom[100];
    if (fscanf(fichier_notes, "%[^,],%[^,],%lf,%lf,%lf,%lf",
        prenom, nom, &notes[0], &notes[1], &notes[2], &notes[3]) !=6) {
        printf("Format de fichier incorrect");
        exit(EXIT_FAILURE);
    }
    printf("Nom complet: %s %s\n", prenom, nom);
    for (int i=0; i<4; i++) {
        printf("Note %d: %.2lf\n", i, notes[i]);
    }


    fclose(fichier_notes);

    FILE* fichier_demo = fopen("../fichier_demo.txt", "w");
    if (fichier_demo == NULL) {
        printf("Erreur d'ouverture du fichier\n");
        exit(EXIT_FAILURE);
    }

    fprintf(fichier_demo, "Le note de : %s %s\n", prenom, nom);
    for (int i=0; i<4; i++) {
        fprintf(fichier_demo,"Note num. %d: %.2lf\n", i+i, notes[i]);
    }

    fclose(fichier_demo);



    return 0;
}
