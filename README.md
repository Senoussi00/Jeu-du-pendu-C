# Jeu du Pendu - ISGA 2023/2024

Projet de mini-jeu realise en C dans le cadre de la 1ere annee preparatoire a l'ISGA.

Encadre par : M. Mohammed BAIDADA
Realise par : KOTOKO Senoussi Ahmat, BOUGZAJE Nouhaila, BAH Amadou Lamrana, SANOU Mohamed Ibrahima

## Structure du projet

```
pendu/
├── Menu.c       -> Menu principal et boucle du jeu
├── pendu.c      -> Logique du jeu (affichage pendu, score, parties)
├── pendu.h      -> En-tetes et structures
├── dico.c       -> Fonctions du dictionnaire
├── dico.h       -> En-tetes du dictionnaire
├── dico.txt     -> Liste des mots
└── README.md
```

## Fonctionnalites

- Menu complet : Nouvelle partie, Scores, Changer de joueur, Aide, Quitter
- 4 niveaux de difficulte : Facile (8 erreurs), Normal (6), Difficile (4), Expert (2)
- Affichage anime du pendu etape par etape
- Tableau des scores trie automatiquement
- Calcul du score selon les erreurs, la longueur du mot et le niveau

## Compilation

### Linux / Mac
```bash
gcc -Wall -o pendu Menu.c pendu.c dico.c -lm
./pendu
```

### Windows (MinGW)
```bash
gcc -Wall -o pendu.exe Menu.c pendu.c dico.c -lm
pendu.exe
```

## Calcul du score

score = (erreurs_restantes x 10 + longueur_mot x 5) x multiplicateur_niveau

Multiplicateur : 1 (Facile), 2 (Normal), 3 (Difficile), 4 (Expert)

## Dictionnaire

Le fichier dico.txt contient les mots a deviner (un mot par ligne).
Vous pouvez l'enrichir librement avec d'autres mots.
