#include <iostream>
using namespace std;
#include "affichageTxt.h"
#include "oxygene.h"

int main()
{
    // Tests regression
    // Joueur::testRegression();
    // Planete::testRegression();
    // Jeu::testRegression();

    AffichageTxt affichageTxt(1920, 1080);
    affichageTxt.boucle();

    // AffichageTxt window;
    // window.boucle();

    // Oxygene oxygene;
    // bool test = false;

    // oxygene.start();
    // cout << "start" << endl;

    // while (!test){
    // test = oxygene.perdu(5s);
    // cout << "perdu: " << test << endl;
    // }

    return 0;
}