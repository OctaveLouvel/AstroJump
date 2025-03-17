#include <iostream>
using namespace std;
#include "joueur.h"
#include "planete.h"
#include "affichageTxt.h"

int main(){
    //Joueur::testRegression();
    //Planete::testRegression();
    
    Jeu jeu(100, 100);
    boucleTxt(jeu);


    return 0;
}