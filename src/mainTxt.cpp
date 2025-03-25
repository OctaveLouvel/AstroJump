#include <iostream>
using namespace std;
#include "affichageTxt.h"

int main(){
    //Tests regression
    //Joueur::testRegression();
    //Planete::testRegression();
    
    AffichageTxt affichageTxt(1920,1080);
    affichageTxt.boucle();

    Jeu::testRegression();

    return 0;
}