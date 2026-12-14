#ifndef CASSE_BRIQUE_H
#define CASSE_BRIQUE_H

typedef struct {
    char grille[25][30];
    int balle_gd;
    int balle_hb;
    int direction_gd;
    int direction_hb;
    int plateforme;
    int score;
    int niveau;
    int tours;
    int delai;
    int perdu;
    int quitter;
} Jeu;

void initialiserBriques(Jeu *jeu);
void initialiserJeu(Jeu *jeu);

void afficherJeu(const Jeu *jeu);

char lireCommandeNonBloquante();

void deplacerPlateforme(Jeu *jeu, char commande);
void avancerBalle(Jeu *jeu);
int compterBriques(const Jeu *jeu);


#endif