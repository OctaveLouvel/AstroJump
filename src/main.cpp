#include <iostream>
using namespace std;
#include "jeu.h"
#include "affichageTxt.h"

int main(){
    //Joueur::testRegression();
    //Planete::testRegression();
    
    AffichageTxt affichage;
    Jeu jeu(192, 108, affichage);

    jeu.boucleJeu();

    return 0;
}