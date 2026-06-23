#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "pendu.h"
#include "dico.h"

// ============================================================
//  Affichage du pendu selon le nombre d'erreurs
// ============================================================
void afficherPendu(int erreurs) {
    printf("\n");
    switch (erreurs) {
        case 0:
            printf("  +---+\n");
            printf("  |   |\n");
            printf("      |\n");
            printf("      |\n");
            printf("      |\n");
            printf("      |\n");
            printf("=========\n");
            break;
        case 1:
            printf("  +---+\n");
            printf("  |   |\n");
            printf("  O   |\n");
            printf("      |\n");
            printf("      |\n");
            printf("      |\n");
            printf("=========\n");
            break;
        case 2:
            printf("  +---+\n");
            printf("  |   |\n");
            printf("  O   |\n");
            printf("  |   |\n");
            printf("      |\n");
            printf("      |\n");
            printf("=========\n");
            break;
        case 3:
            printf("  +---+\n");
            printf("  |   |\n");
            printf("  O   |\n");
            printf(" /|   |\n");
            printf("      |\n");
            printf("      |\n");
            printf("=========\n");
            break;
        case 4:
            printf("  +---+\n");
            printf("  |   |\n");
            printf("  O   |\n");
            printf(" /|\\  |\n");
            printf("      |\n");
            printf("      |\n");
            printf("=========\n");
            break;
        case 5:
            printf("  +---+\n");
            printf("  |   |\n");
            printf("  O   |\n");
            printf(" /|\\  |\n");
            printf(" /    |\n");
            printf("      |\n");
            printf("=========\n");
            break;
        case 6:
        default:
            printf("  +---+\n");
            printf("  |   |\n");
            printf("  O   |\n");
            printf(" /|\\  |\n");
            printf(" / \\  |\n");
            printf("      |\n");
            printf("=========\n");
            break;
    }
    printf("\n");
}

// ============================================================
//  Afficher le mot avec les lettres trouvees et les "_"
// ============================================================
void afficherMot(char* mot, char* lettresTrouvees) {
    int longueur = strlen(mot);
    printf("  Mot : ");
    for (int i = 0; i < longueur; i++) {
        char c = toupper(mot[i]);
        if (strchr(lettresTrouvees, c) != NULL)
            printf("%c ", c);
        else
            printf("_ ");
    }
    printf("\n");
}

// ============================================================
//  Afficher les lettres deja essayees
// ============================================================
void afficherLettresEssayees(char* essayees, int nbEssayees) {
    printf("  Lettres essayees : ");
    for (int i = 0; i < nbEssayees; i++)
        printf("%c ", essayees[i]);
    printf("\n");
}

// ============================================================
//  Verifier si le mot est entierement trouve
// ============================================================
int motTrouve(char* mot, char* lettresTrouvees) {
    for (int i = 0; i < (int)strlen(mot); i++) {
        if (strchr(lettresTrouvees, toupper(mot[i])) == NULL)
            return 0;
    }
    return 1;
}

// ============================================================
//  Nombre de tentatives selon le niveau
// ============================================================
int tentativesMax(int niveau) {
    switch (niveau) {
        case 1: return 8;   // Facile   : 8 erreurs autorisees
        case 2: return 6;   // Normal   : 6 erreurs autorisees
        case 3: return 4;   // Difficile: 4 erreurs autorisees
        case 4: return 2;   // Expert   : 2 erreurs autorisees
        default: return 6;
    }
}

char* nomNiveau(int niveau) {
    switch (niveau) {
        case 1: return "Facile";
        case 2: return "Normal";
        case 3: return "Difficile";
        case 4: return "Expert";
        default: return "Inconnu";
    }
}

// ============================================================
//  Calcul du score
// ============================================================
static int calculerScore(int erreurs, int tentatives, int longueurMot, int niveau) {
    int base = (tentatives - erreurs) * 10;
    int bonus = longueurMot * 5;
    int multiplicateur = niveau;
    return (base + bonus) * multiplicateur;
}

// ============================================================
//  Partie principale
// ============================================================
int jouerPartie(int niveau, char* nomJoueur) {
    char mot[MAX_MOT] = "";
    char lettresTrouvees[MAX_MOT] = "";
    char essayees[26] = "";
    int  nbEssayees = 0;
    int  erreurs = 0;
    int  maxErreurs = tentativesMax(niveau);
    char saisie[10];
    char lettre;

    // Adapter l'affichage du pendu aux niveaux (max 6 erreurs affichees)
    int erreursAffichage = erreurs;

    if (!piocherMot(mot)) {
        printf("Erreur : impossible de choisir un mot.\n");
        return 0;
    }

    // Mettre le mot en majuscules
    for (int i = 0; i < (int)strlen(mot); i++)
        mot[i] = toupper(mot[i]);

    printf("\n  Bienvenue %s ! Niveau : %s (%d erreurs max)\n",
           nomJoueur, nomNiveau(niveau), maxErreurs);
    printf("  Le mot a deviner contient %d lettres.\n\n", (int)strlen(mot));

    while (erreurs < maxErreurs && !motTrouve(mot, lettresTrouvees)) {

        // Calcul erreurs pour l'affichage du pendu (ramene sur 6)
        erreursAffichage = (erreurs * 6) / maxErreurs;
        afficherPendu(erreursAffichage);

        printf("  Erreurs : %d / %d\n", erreurs, maxErreurs);
        afficherMot(mot, lettresTrouvees);
        afficherLettresEssayees(essayees, nbEssayees);

        // Saisie d'une lettre
        printf("\n  Entrez une lettre : ");
        scanf("%9s", saisie);
        lettre = toupper(saisie[0]);

        // Vider le buffer
        while (getchar() != '\n');

        // Verifier que c'est bien une lettre
        if (!isalpha(lettre)) {
            printf("  !! Entrez une lettre valide !!\n");
            continue;
        }

        // Verifier si deja essayee
        if (strchr(essayees, lettre) != NULL) {
            printf("  !! Vous avez deja essaye la lettre '%c' !!\n", lettre);
            continue;
        }

        // Ajouter dans les essayees
        essayees[nbEssayees++] = lettre;
        essayees[nbEssayees] = '\0';

        // Verifier si la lettre est dans le mot
        if (strchr(mot, lettre) != NULL) {
            lettresTrouvees[strlen(lettresTrouvees)] = lettre;
            printf("  >> Bonne lettre !\n");
        } else {
            erreurs++;
            printf("  >> Mauvaise lettre ! (%d erreur%s)\n",
                   erreurs, erreurs > 1 ? "s" : "");
        }

        #ifdef _WIN32
        system("cls");
        #else
        system("clear");
        #endif
    }

    // Resultat final
    afficherPendu((erreurs >= maxErreurs) ? 6 : (erreurs * 6) / maxErreurs);
    afficherMot(mot, lettresTrouvees);

    if (motTrouve(mot, lettresTrouvees)) {
        int score = calculerScore(erreurs, maxErreurs, strlen(mot), niveau);
        printf("\n  *** FELICITATIONS %s ! Vous avez trouve le mot : %s ***\n", nomJoueur, mot);
        printf("  Score obtenu : %d points\n\n", score);
        return score;
    } else {
        printf("\n  *** PERDU ! Le mot etait : %s ***\n\n", mot);
        return 0;
    }
}

// ============================================================
//  Affichage du tableau des scores
// ============================================================
void afficherScores(Joueur* scores, int nbJoueurs) {
    if (nbJoueurs == 0) {
        printf("\n  Aucun score enregistre.\n\n");
        return;
    }

    // Tri par score decroissant (tri a bulles)
    for (int i = 0; i < nbJoueurs - 1; i++) {
        for (int j = 0; j < nbJoueurs - 1 - i; j++) {
            if (scores[j].score < scores[j + 1].score) {
                Joueur tmp = scores[j];
                scores[j] = scores[j + 1];
                scores[j + 1] = tmp;
            }
        }
    }

    printf("\n  ╔══════════════════════════════════════════╗\n");
    printf("  ║         TABLEAU DES SCORES               ║\n");
    printf("  ╠══════╦════════════════╦════════╦═════════╣\n");
    printf("  ║  #   ║ Joueur         ║ Score  ║ Niveau  ║\n");
    printf("  ╠══════╬════════════════╬════════╬═════════╣\n");

    for (int i = 0; i < nbJoueurs; i++) {
        printf("  ║  %-3d ║ %-14s ║ %-6d ║ %-7s ║\n",
               i + 1,
               scores[i].nom,
               scores[i].score,
               nomNiveau(scores[i].niveau));
    }
    printf("  ╚══════╩════════════════╩════════╩═════════╝\n\n");
}

// ============================================================
//  Sauvegarder un score
// ============================================================
void sauvegarderScore(Joueur* scores, int* nbJoueurs, char* nom, int score, int niveau) {
    if (*nbJoueurs >= MAX_JOUEURS) {
        // Remplacer le plus petit score si la liste est pleine
        int minIdx = 0;
        for (int i = 1; i < *nbJoueurs; i++) {
            if (scores[i].score < scores[minIdx].score)
                minIdx = i;
        }
        if (score > scores[minIdx].score) {
            strncpy(scores[minIdx].nom, nom, MAX_NOM - 1);
            scores[minIdx].score  = score;
            scores[minIdx].niveau = niveau;
        }
    } else {
        strncpy(scores[*nbJoueurs].nom, nom, MAX_NOM - 1);
        scores[*nbJoueurs].score  = score;
        scores[*nbJoueurs].niveau = niveau;
        (*nbJoueurs)++;
    }
}
