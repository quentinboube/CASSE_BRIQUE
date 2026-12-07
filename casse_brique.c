#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include <conio.h>
#include "casse_brique.h"

void def_aire_jeu(char aire_jeu[15][30], char balle, char barre[5]){
    for (int i= 0 ; i < 15 ; i++){
        for (int j= 0 ; j < 30 ; j++){
            if (i==0){
                aire_jeu[i][j] = '_';
            } 
            else if (j==0 || j==29){
                aire_jeu[i][j] = '|';
            }
            else if (i==14){
                aire_jeu[i][j] = '~';
            }
            else if (i==3 && j==15){
                aire_jeu[i][j] = balle;
            }
            else if (i==2){
                aire_jeu[i][j] = '#';
            }
            else if (i==13 && j>=12 && j<=16){
                aire_jeu[i][j] = barre[j-12];
            }
            else {
                aire_jeu[i][j] = ' ';
            }
            printf("%c", aire_jeu[i][j]);
        }
        printf("\n");
    }
}