#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "dico.h"

int nombreAleatoire(int max) {
    return rand() % max;
}

int piocherMot(char* mot) {
    FILE* fichier = fopen("dico.txt", "r");
    if (fichier == NULL) {
        printf("Erreur: impossible d'ouvrir dico.txt\n");
        return 0;
    }

    // Compter le nombre de mots
    int nbMots = 0;
    char ligne[50];
    while (fgets(ligne, sizeof(ligne), fichier)) {
        // Ignorer les lignes vides
        if (ligne[0] != '\n' && ligne[0] != '\r' && strlen(ligne) > 1)
            nbMots++;
    }

    if (nbMots == 0) {
        fclose(fichier);
        return 0;
    }

    // Choisir un mot aleatoire
    int choix = nombreAleatoire(nbMots);
    rewind(fichier);

    int i = 0;
    while (fgets(ligne, sizeof(ligne), fichier)) {
        if (ligne[0] == '\n' || ligne[0] == '\r' || strlen(ligne) <= 1)
            continue;
        if (i == choix) {
            // Enlever le '\n' en fin de ligne
            ligne[strcspn(ligne, "\r\n")] = '\0';
            strcpy(mot, ligne);
            fclose(fichier);
            return 1;
        }
        i++;
    }

    fclose(fichier);
    return 0;
}
