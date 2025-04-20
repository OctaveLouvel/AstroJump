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

    return 0;
}