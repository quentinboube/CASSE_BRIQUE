#include <windows.h>
#include "casse_brique.h"

int main(){
    Jeu jeu;
    char commande;

    initialiserJeu(&jeu);

    while (!jeu.perdu && !jeu.quitter) {
        afficherJeu(&jeu);

        commande = lireCommandeNonBloquante();
        deplacerPlateforme(&jeu, commande);
        if (jeu.quitter) {
            break;
        }

        avancerBalle(&jeu);

        
        if (compterBriques(&jeu) == 0) {
            initialiserBriques(&jeu);
        }

        
        Sleep(jeu.delai);
    }

    
    return 0;
}
