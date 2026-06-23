#ifndef DEF_PENDU
#define DEF_PENDU

#define MAX_MOT     50
#define MAX_JOUEURS 10
#define MAX_NOM     30

// Structure d'un joueur dans le tableau des scores
typedef struct {
    char nom[MAX_NOM];
    int  score;
    int  niveau;
} Joueur;

// Prototypes
void afficherPendu(int erreurs);
void afficherMot(char* mot, char* lettresTrouvees);
void afficherLettresEssayees(char* essayees, int nbEssayees);
int  jouerPartie(int niveau, char* nomJoueur);
void afficherScores(Joueur* scores, int nbJoueurs);
void sauvegarderScore(Joueur* scores, int* nbJoueurs, char* nom, int score, int niveau);
int  motTrouve(char* mot, char* lettresTrouvees);
int  tentativesMax(int niveau);
char* nomNiveau(int niveau);

#endif
