#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "pendu.h"
#include "dico.h"

// ============================================================
//  Afficher le titre du jeu
// ============================================================
void afficherTitre() {
    printf("\n");
    printf("  ╔══════════════════════════════════════════════╗\n");
    printf("  ║                                              ║\n");
    printf("  ║       *** JEU DU PENDU ***                  ║\n");
    printf("  ║       ISGA - 1ere annee preparatoire        ║\n");
    printf("  ║                                              ║\n");
    printf("  ╚══════════════════════════════════════════════╝\n\n");
}

// ============================================================
//  Afficher l'aide
// ============================================================
void afficherAide() {
    printf("\n");
    printf("  ╔══════════════════════════════════════════════╗\n");
    printf("  ║                  AIDE                        ║\n");
    printf("  ╠══════════════════════════════════════════════╣\n");
    printf("  ║  But du jeu :                                ║\n");
    printf("  ║  Deviner un mot lettre par lettre avant      ║\n");
    printf("  ║  que le bonhomme soit pendu !                ║\n");
    printf("  ║                                              ║\n");
    printf("  ║  Niveaux de difficulte :                     ║\n");
    printf("  ║  - Facile    : 8 erreurs autorisees          ║\n");
    printf("  ║  - Normal    : 6 erreurs autorisees          ║\n");
    printf("  ║  - Difficile : 4 erreurs autorisees          ║\n");
    printf("  ║  - Expert    : 2 erreurs autorisees          ║\n");
    printf("  ║                                              ║\n");
    printf("  ║  Calcul du score :                           ║\n");
    printf("  ║  (tentatives restantes x 10 +               ║\n");
    printf("  ║   longueur du mot x 5) x multiplicateur     ║\n");
    printf("  ║                                              ║\n");
    printf("  ║  Appuyez sur ENTREE pour continuer...       ║\n");
    printf("  ╚══════════════════════════════════════════════╝\n\n");
}

// ============================================================
//  MAIN
// ============================================================
int main() {
    srand((unsigned int)time(NULL));

    Joueur scores[MAX_JOUEURS];
    int    nbJoueurs = 0;
    int    choix1, choix2;
    char   nomJoueur[MAX_NOM] = "Joueur";

    do {
        #ifdef _WIN32
        system("cls");
        #else
        system("clear");
        #endif

        afficherTitre();
        printf("  Joueur actuel : %s\n\n", nomJoueur);
        printf("  1 ... Nouvelle partie\n");
        printf("  2 ... Tableau des scores\n");
        printf("  3 ... Changer de joueur\n");
        printf("  4 ... Aide\n");
        printf("  0 ... Quitter\n\n");
        printf("  Votre choix : ");
        scanf("%d", &choix1);
        while (getchar() != '\n');

        #ifdef _WIN32
        system("cls");
        #else
        system("clear");
        #endif

        switch (choix1) {

            // --------------------------------------------------
            case 1: // Nouvelle partie
            // --------------------------------------------------
                printf("\n  Choisissez un niveau de difficulte :\n\n");
                printf("  1 ... Facile     (8 erreurs max)\n");
                printf("  2 ... Normal     (6 erreurs max)\n");
                printf("  3 ... Difficile  (4 erreurs max)\n");
                printf("  4 ... Expert     (2 erreurs max)\n\n");
                printf("  Votre choix : ");
                scanf("%d", &choix2);
                while (getchar() != '\n');

                if (choix2 < 1 || choix2 > 4) {
                    printf("\n  !! Choix invalide !!\n");
                    printf("  Appuyez sur ENTREE...");
                    getchar();
                    break;
                }

                #ifdef _WIN32
                system("cls");
                #else
                system("clear");
                #endif

                {
                    int score = jouerPartie(choix2, nomJoueur);
                    if (score > 0) {
                        sauvegarderScore(scores, &nbJoueurs, nomJoueur, score, choix2);
                    }
                }

                printf("  Appuyez sur ENTREE pour continuer...");
                getchar();
                break;

            // --------------------------------------------------
            case 2: // Tableau des scores
            // --------------------------------------------------
                afficherScores(scores, nbJoueurs);
                printf("  Appuyez sur ENTREE pour continuer...");
                getchar();
                break;

            // --------------------------------------------------
            case 3: // Changer de joueur
            // --------------------------------------------------
                printf("\n  Entrez votre nom : ");
                fgets(nomJoueur, MAX_NOM, stdin);
                nomJoueur[strcspn(nomJoueur, "\r\n")] = '\0';
                if (strlen(nomJoueur) == 0)
                    strcpy(nomJoueur, "Joueur");
                printf("  Bienvenue, %s !\n", nomJoueur);
                printf("  Appuyez sur ENTREE pour continuer...");
                getchar();
                break;

            // --------------------------------------------------
            case 4: // Aide
            // --------------------------------------------------
                afficherAide();
                getchar();
                break;

            // --------------------------------------------------
            case 0: // Quitter
            // --------------------------------------------------
                #ifdef _WIN32
                system("cls");
                #else
                system("clear");
                #endif
                printf("\n  Au revoir %s ! A bientot !\n\n", nomJoueur);
                break;

            default:
                printf("\n  !! Entree invalide !!\n");
                printf("  Appuyez sur ENTREE...");
                getchar();
                break;
        }

    } while (choix1 != 0);

    return 0;
}
