#include <iostream>
using namespace std;
#include "affichageSDL.h"

int main()
{
    // Tests regression
    // Joueur::testRegression();
    // Planete::testRegression();

    // Avec SDL
    AffichageSDL affichageSdl(1920, 1080);
    affichageSdl.boucleNiveau();

    return 0;
}