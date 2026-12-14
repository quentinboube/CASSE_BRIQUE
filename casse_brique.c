#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <conio.h>  
#include "casse_brique.h"

void initialiserBriques(Jeu *jeu){
    int i, j;

    for (i = 0; i < 25; i++) {
        for (j = 0; j < 30; j++) {
            if (i >= 1 && i < 1 + 5) {
                jeu->grille[i][j] = '#';
            } else {
                jeu->grille[i][j] = ' ';
            }
        }
    }
}


void initialiserJeu(Jeu *jeu){
    initialiserBriques(jeu);

    jeu->plateforme = (30 - 7) / 2;
    jeu->balle_gd = 30 / 2;
    jeu->balle_hb = 25 - 3;
    jeu->direction_gd = 1;
    jeu->direction_hb = -1;

    jeu->score = 0;
    jeu->niveau = 1;
    jeu->tours = 0;
    jeu->delai = 150;
    jeu->perdu = 0;
    jeu->quitter = 0;
}

void afficherJeu(const Jeu *jeu){
    int i, j;

    system("cls");

  
    for (j = 0; j < 30 + 2; j++) {
        printf("-");
    }
    printf("\n");

    for (i = 0; i < 25; i++) {
        printf("|");
        for (j = 0; j < 30; j++) {
            if (i == jeu->balle_hb && j == jeu->balle_gd) {
                printf("%c", 'O');
            } 
            else if (i == 25 - 1 && j >= jeu->plateforme && j < jeu->plateforme + 7) {
                printf("%c", '=');
            } 
            else {
                printf("%c", jeu->grille[i][j]);
            }
        }
        printf("|\n");
    }

    
    for (j = 0; j < 30 + 2; j++) {
        printf("-");
    }
    printf("\n");

    printf("Score : %d   Niveau : %d\n", jeu->score, jeu->niveau);
    printf("q : gauche | d : droite | s : quitter\n");
}


char lireCommandeNonBloquante(){
    if (_kbhit()) {
        return (char)_getch();
    }
    return 0;
}


void deplacerPlateforme(Jeu *jeu, char commande){
    if (commande == 'q') {
        if (jeu->plateforme > 0) {
            jeu->plateforme--;
        }
    } else if (commande == 'd') {
        if (jeu->plateforme + 7 < 30) {
            jeu->plateforme++;
        }
    } else if (commande == 's') {
        jeu->quitter = 1;
    }
}


int compterBriques(const Jeu *jeu){
    int i, j, total = 0;

    for (i = 0; i < 25; i++) {
        for (j = 0; j < 30; j++) {
            if (jeu->grille[i][j] == '#') {
                total++;
            }
        }
    }
    return total;
}


void avancerBalle(Jeu *jeu){
    int nx = jeu->balle_gd + jeu->direction_gd;
    int ny = jeu->balle_hb + jeu->direction_hb;

    
    if (nx < 0 || nx >= 30) {
        jeu->direction_gd = -jeu->direction_gd;
        nx = jeu->balle_gd + jeu->direction_gd;
    }

    
    if (ny < 0) {
        jeu->direction_hb = -jeu->direction_hb;
        ny = jeu->balle_hb + jeu->direction_hb;
    }

    
    if (ny >= 0 && ny < 25 - 1 && jeu->grille[ny][nx] == '#') {
        jeu->grille[ny][nx] = ' ';
        jeu->score += 10;
        jeu->direction_hb = -jeu->direction_hb;
        
        nx = jeu->balle_gd;
        ny = jeu->balle_hb;
    }
    
    else if (ny >= 25 - 1) {
        if (nx >= jeu->plateforme && nx < jeu->plateforme + 7) {
            jeu->direction_hb = -1;
            ny = jeu->balle_hb + jeu->direction_hb;
        } else {
            jeu->perdu = 1;
            return;
        }
    }

    jeu->balle_gd = nx;
    jeu->balle_hb = ny;
}


