#include <iostream>
using namespace std;
#include "affichageTxt.h"

int main(){
    //Tests regression
    //Joueur::testRegression();
    //Planete::testRegression();
    
    AffichageTxt affichageTxt(1920,1080);
    affichageTxt.boucle();
    //AffichageTxt window;
    //window.boucleTxt();

    Jeu::testRegression();

    return 0;
}