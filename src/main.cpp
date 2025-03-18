#include <iostream>
using namespace std;
#include "jeu.h"
#include "affichageTxt.h"

int main(){
    //Joueur::testRegression();
    //Planete::testRegression();
    
    Jeu jeu(192, 108);

    jeu.boucleJeu();

    return 0;
}